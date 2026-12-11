//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
#ifndef domainsModule_h
#define domainsModule_h

#include "/lib/include/inventory.h"

private mapping holdings = ([]);
private mapping henchmen = ([]);

private string *honoraryTitles = ({});

static nomask mapping sendDomains();

/////////////////////////////////////////////////////////////////////////////
private nomask mapping snapshotHenchmanInventory(object worker)
{
    mapping ret = ([ "inventory": ([]) ]);

    foreach (object item in all_inventory(worker))
    {
        string *inherits = inherit_list(item);

        if (member(inherits, "/lib/core/baseSelector.c") < 0 &&
            member(inherits, "/lib/modules/guilds/researchChooser.c") < 0 &&
            member(inherits, "/lib/items/modifierObject.c") < 0)
        {
            ret["inventory"][object_name(item)] = ([
                "data": item->query("all"),
                "isEquipped": worker->isEquipped(item)
            ]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreHenchmanInventory(object worker, mapping data)
{
    if (mappingp(data["inventory"]))
    {
        foreach (string item, mapping itemData in data["inventory"])
        {
            object itemObject;
            mixed errors = catch(itemObject = clone_object(
                regreplace(item, "#[0-9]+$", ".c", 1)));

            if (!errors && objectp(itemObject))
            {
                itemObject->set("all", itemData["data"]);
                errors = catch(move_object(itemObject, worker));

                if (!errors && itemData["isEquipped"] &&
                    ((member(inherit_list(itemObject),
                        "/lib/items/armor.c") > -1) ||
                    (member(inherit_list(itemObject),
                        "/lib/items/weapon.c") > -1)))
                {
                    string equipString = itemObject->query("name");
                    if (itemObject->query("equipment locations") == Ring2)
                    {
                        equipString = "second " + equipString;
                    }
                    else if (itemObject->query("blueprint") == "ring")
                    {
                        equipString = "first " + equipString;
                    }

                    errors = catch(itemObject->equip(equipString));
                }
            }

            if (errors || !objectp(itemObject))
            {
                if (objectp(itemObject))
                {
                    destruct(itemObject);
                }
                raise_error(sprintf("Could not restore henchman item %s.\n",
                    item));
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping saveHenchmanRecords()
{
    mapping ret = ([]);

    foreach (string location, mapping workers in henchmen)
    {
        ret[location] = ([]);
        foreach (string key, object worker in workers)
        {
            if (objectp(worker) &&
                function_exists("getFollowerData", worker) &&
                function_exists("isEquipped", worker))
            {
                ret[location][key] = ([
                    "record version": 1,
                    "follower data": worker->getFollowerData(),
                    "inventory data": snapshotHenchmanInventory(worker)
                ]);
            }
            else
            {
                raise_error(sprintf("Cannot persist invalid henchman record "
                    "%s at %s.\n", key, location));
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyDomainValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyDomainValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int i = 0; i < sizeof(value); i++)
        {
            ret[i] = copyDomainValue(value[i]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int henchmanRosterIdExists(string rosterId)
{
    int ret = 0;

    foreach (string location, mapping workers in henchmen)
    {
        ret ||= member(workers, rosterId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string newHenchmanRosterId()
{
    int serial = 1;
    string rosterId = sprintf("worker-%d-%d", time(), random(1000000000));

    while (henchmanRosterIdExists(rosterId))
    {
        rosterId = sprintf("worker-%d-%d-%d", time(),
            random(1000000000), serial++);
    }
    return rosterId;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getHenchmanById(string rosterId)
{
    object ret = 0;

    if (stringp(rosterId) && sizeof(rosterId))
    {
        foreach (string location, mapping workers in henchmen)
        {
            if (member(workers, rosterId) && objectp(workers[rosterId]))
            {
                ret = workers[rosterId];
                break;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void migrateProjectWorkerAssignments(string location,
    mapping legacyKeys, mapping ambiguousLegacyKeys)
{
    if (member(holdings, location) &&
        mappingp(holdings[location]["pending projects"]))
    {
        foreach (string element, mapping project
            in holdings[location]["pending projects"])
        {
            if (mappingp(project) &&
                mappingp(project["assigned workers"]))
            {
                foreach (string workerType, mapping selections
                    in project["assigned workers"])
                {
                    mapping migrated = ([]);
                    foreach (string oldKey, mapping selection in selections)
                    {
                        string rosterId = 0;
                        if (mappingp(selection) &&
                            stringp(selection["worker id"]))
                        {
                            rosterId = selection["worker id"];
                        }
                        else if (!member(ambiguousLegacyKeys, oldKey) &&
                            member(legacyKeys, oldKey))
                        {
                            rosterId = legacyKeys[oldKey];
                        }

                        if (stringp(rosterId) &&
                            objectp(getHenchmanById(rosterId)) &&
                            !member(migrated, rosterId))
                        {
                            selection["worker id"] = rosterId;
                            if (!member(selection, "worker name"))
                            {
                                selection["worker name"] =
                                    getHenchmanById(rosterId)->short();
                            }
                            migrated[rosterId] = selection;
                        }
                        else
                        {
                            if (mappingp(selection))
                            {
                                selection["legacy unresolved"] = 1;
                            }
                            migrated[oldKey] = selection;
                        }
                    }
                    project["assigned workers"][workerType] = migrated;
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
static nomask void loadDomains(mapping data, object persistence)
{
    if (isValidPersistenceObject(persistence))
    {
        if (mappingp(data["holdings"]) && mappingp(data["henchmen"]))
        {
            holdings = copyDomainValue(data["holdings"]);
            henchmen = ([]);
            mapping legacyKeys = ([]);
            mapping ambiguousLegacyKeys = ([]);

            foreach (string location, mapping workers in data["henchmen"])
            {
                henchmen[location] = ([]);
                foreach (string key, mapping record in workers)
                {
                    if (!mappingp(record) ||
                        (record["record version"] != 1) ||
                        !stringp(record["follower data"]) ||
                        !mappingp(record["inventory data"]) ||
                        !mappingp(record["inventory data"]["inventory"]))
                    {
                        raise_error(sprintf("Invalid saved henchman record "
                            "%s at %s: %O.\n", key, location, record));
                    }
                    else
                    {
                        object worker =
                            clone_object("/lib/realizations/henchman.c");
                        int restored =
                            worker->restoreFollowerData(
                                record["follower data"]);

                        if (restored)
                        {
                            worker->setLeader(this_object(), 1);
                            restoreHenchmanInventory(worker,
                                record["inventory data"]);

                            string rosterId = worker->rosterId();
                            if (!stringp(rosterId) || !sizeof(rosterId))
                            {
                                rosterId = newHenchmanRosterId();
                            }
                            else if (henchmanRosterIdExists(rosterId))
                            {
                                destruct(worker);
                                raise_error(sprintf("Duplicate henchman "
                                    "roster ID %s in saved domain data.\n",
                                    rosterId));
                            }
                            worker->setRosterId(rosterId);
                            henchmen[location][rosterId] = worker;
                            if (member(legacyKeys, key))
                            {
                                m_delete(legacyKeys, key);
                                ambiguousLegacyKeys[key] = 1;
                            }
                            else if (!member(ambiguousLegacyKeys, key))
                            {
                                legacyKeys[key] = rosterId;
                            }
                        }
                        else
                        {
                            destruct(worker);
                            raise_error(sprintf("Could not restore saved "
                                "henchman record %s at %s.\n", key,
                                location));
                        }
                    }
                }
            }
            foreach (string location in m_indices(holdings))
            {
                migrateProjectWorkerAssignments(location,
                    legacyKeys, ambiguousLegacyKeys);
            }
            getService("domain")->reconcilePendingDomainProjects(
                this_object());
            getService("dueWork")->reconcileDomainProductionForPlayer(
                this_object(), 0);
        }
        else
        {
            raise_error("Runtime domain snapshot is missing holdings or "
                "henchmen data.\n");
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
static nomask mapping sendDomains()
{
    mapping ret = ([
        "holdings": holdings + ([]),
        "henchmen": saveHenchmanRecords()
    ]);

    return ret;
}

#endif
