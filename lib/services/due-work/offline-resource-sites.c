//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
#include "/lib/include/inventory.h"

virtual inherit "/lib/services/due-work/domain-production.c";

#define MAX_RESOURCE_SITE_ORDERS_PER_OWNER 64
#define RUN_INTERVAL 5

/////////////////////////////////////////////////////////////////////////////
private nomask int restoreSavedWorkerEquipment(object worker,
    mapping record)
{
    int ret = mappingp(record["inventory data"]) &&
        mappingp(record["inventory data"]["inventory"]);

    if (ret)
    {
        mapping inventory = record["inventory data"]["inventory"];
        foreach (string item, mapping itemData in inventory)
        {
            if (mappingp(itemData) && itemData["isEquipped"])
            {
                object itemObject;
                mixed errors = catch(itemObject = clone_object(
                    regreplace(item, "#[0-9]+$", ".c", 1)); nolog);
                if (!errors && objectp(itemObject))
                {
                    itemObject->set("all", itemData["data"]);
                    errors = catch(move_object(itemObject, worker); nolog);
                    if (!errors &&
                        ((member(inherit_list(itemObject),
                            "/lib/items/armor.c") > -1) ||
                        (member(inherit_list(itemObject),
                            "/lib/items/weapon.c") > -1)))
                    {
                        string equipString = itemObject->query("name");
                        if (itemObject->query("equipment locations") ==
                            Ring2)
                        {
                            equipString = "second " + equipString;
                        }
                        else if (itemObject->query("blueprint") == "ring")
                        {
                            equipString = "first " + equipString;
                        }
                        errors = catch(itemObject->equip(equipString);
                            nolog);
                    }
                }
                if (errors || !objectp(itemObject))
                {
                    ret = 0;
                    if (objectp(itemObject))
                    {
                        destruct(itemObject);
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int savedResourceSiteWorkerIsAssigned(mapping domainData,
    string location, string rosterId, string role, string siteIdentity,
    mapping workOrder)
{
    int ret = 0;
    mapping henchmen = mappingp(domainData["henchmen"]) ?
        domainData["henchmen"] : ([]);
    mapping workers = mappingp(henchmen[location]) ?
        henchmen[location] : ([]);

    if (member(workers, rosterId) && mappingp(workers[rosterId]))
    {
        mapping record = workers[rosterId];
        object worker = clone_object("/lib/realizations/henchman.c");
        mixed errors = 0;
        if (record["record version"] == 1 &&
            stringp(record["follower data"]))
        {
            errors = catch(worker->restoreFollowerData(
                record["follower data"]); nolog);
        }
        else
        {
            errors = "Invalid saved worker record.";
        }

        if (!errors)
        {
            mapping duty = worker->dutyAssignment();
            ret = worker->rosterId() == rosterId &&
                !worker->isHirelingExpired() &&
                worker->type() == role && mappingp(duty) &&
                duty["duty"] == "harvest site" &&
                duty["reference"] == "resource site:" + siteIdentity;
            if (ret && role == workOrder["worker role"])
            {
                ret = domainResourceSiteToolRequirementIsConfigured(
                    workOrder);
                if (ret && member(workOrder, "required equipment"))
                {
                    ret = restoreSavedWorkerEquipment(worker, record) &&
                        domainResourceSiteWorkerHasRequiredEquipment(
                            workOrder, worker);
                }
            }
        }
        if (objectp(worker))
        {
            foreach (object item in all_inventory(worker))
            {
                destruct(item);
            }
            destruct(worker);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int savedResourceSiteIsStaffed(mapping domainData,
    string location, string siteIdentity, mapping workOrder)
{
    int ret = mappingp(workOrder) &&
        mappingp(workOrder["assigned workers"]);

    if (ret)
    {
        string role = workOrder["worker role"];
        string workerId = workOrder["assigned workers"][role];
        string foremanId = workOrder["assigned workers"]["foreman"];
        ret = stringp(workerId) && sizeof(workerId) &&
            stringp(foremanId) && sizeof(foremanId) &&
            workerId != foremanId &&
            savedResourceSiteWorkerIsAssigned(domainData, location,
                workerId, role, siteIdentity, workOrder) &&
            savedResourceSiteWorkerIsAssigned(domainData, location,
                foremanId, "foreman", siteIdentity, workOrder);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int processOfflineResourceSite(mapping domainData,
    string location, string siteIdentity, mapping workOrder, int now)
{
    return processDomainResourceSiteWorkOrder(workOrder, now,
        savedResourceSiteIsStaffed(domainData, location, siteIdentity,
            workOrder));
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping *collectOfflineResourceSites(mapping holdings)
{
    mapping *ret = ({});
    string *locations = sort_array(m_indices(holdings), (: $1 > $2 :));

    foreach (string location in locations)
    {
        mapping orders = mappingp(holdings[location]
            ["resource site work orders"]) ?
            holdings[location]["resource site work orders"] : ([]);
        string *siteIdentities = sort_array(m_indices(orders),
            (: $1 > $2 :));
        foreach (string siteIdentity in siteIdentities)
        {
            ret += ({ ([
                "location": location,
                "site identity": siteIdentity
            ]) });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int processOfflineResourceSiteBatch(mapping domainData,
    mapping holdings, mapping *resourceSites, int start, int count, int now)
{
    int ret = 0;
    int totalSites = sizeof(resourceSites);

    for (int index = 0; index < count; index++)
    {
        mapping site = resourceSites[(start + index) % totalSites];
        mapping workOrder = holdings[site["location"]]
            ["resource site work orders"][site["site identity"]];
        ret += processOfflineResourceSite(domainData, site["location"],
            site["site identity"], workOrder, now);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processOfflineResourceSites(mapping domainData, int now)
{
    int ret = 0;
    mapping holdings = mappingp(domainData["holdings"]) ?
        domainData["holdings"] : ([]);
    mapping *resourceSites = collectOfflineResourceSites(holdings);
    int totalSites = sizeof(resourceSites);

    if (totalSites > 0)
    {
        int start = (now / RUN_INTERVAL) % totalSites;
        int count = totalSites < MAX_RESOURCE_SITE_ORDERS_PER_OWNER ?
            totalSites : MAX_RESOURCE_SITE_ORDERS_PER_OWNER;
        ret = processOfflineResourceSiteBatch(domainData, holdings,
            resourceSites, start, count, now);
    }
    return ret;
}
