//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";
virtual inherit "/lib/services/domains/sub-services/project-workers.c";
#include "/lib/services/materials/materials.h"

private object MaterialsService = getService("materials");

/////////////////////////////////////////////////////////////////////////////
private nomask mapping sectionMaterialRequirements(string section,
    string selection, mapping construction)
{
    mapping ret = construction["materials"][section] + ([]);

    if (selection && member(BuildingComponents, selection) &&
        member(BuildingComponents[selection], "building materials"))
    {
        mapping additional =
            BuildingComponents[selection]["building materials"];
        foreach (string materialType, int amount in additional)
        {
            ret[materialType] += amount;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validSectionMaterialTypes(object player,
    mapping sectionData, mapping needed, mapping requiredQuantities)
{
    int ret = 1;
    foreach (string materialType, int amount in needed)
    {
        if (amount > 0)
        {
            string materialName = sectionData["materials"][materialType];
            string *availableTypes =
                MaterialsService->getTypes(materialType, player);

            ret &&= stringp(materialName) &&
                member(materials, materialName) &&
                member(availableTypes,
                    materials[materialName]["class"]) > -1;

            if (ret)
            {
                requiredQuantities[materialName] += amount;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validSectionMaterial(object player, string section,
    mapping sectionData, mapping construction, mapping requiredQuantities)
{
    int ret = mappingp(sectionData) &&
        stringp(sectionData["selection"]) &&
        member(BuildingComponents, sectionData["selection"]) &&
        BuildingComponents[sectionData["selection"]]["class"] == section &&
        mappingp(sectionData["materials"]);

    if (ret)
    {
        mapping troopReport = getService("domain")
            ->getTroopProviderGrantReport(sectionData["selection"]);
        ret = mappingp(troopReport) && troopReport["complete"];

        mapping needed = sectionMaterialRequirements(section,
            sectionData["selection"], construction);
        ret = validSectionMaterialTypes(player, sectionData, needed,
            requiredQuantities) && ret;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validSections(object player, mapping construction,
    mapping componentData, mapping requiredQuantities)
{
    mapping requiredSections = member(construction, "materials") &&
        mappingp(construction["materials"]) ?
        construction["materials"] : ([]);
    int ret = member(componentData, "selected sections") &&
        mappingp(componentData["selected sections"]);

    if (ret)
    {
        mapping selectedSections = componentData["selected sections"];

        foreach (string section in m_indices(requiredSections))
        {
            mapping sectionData = selectedSections[section];
            ret &&= validSectionMaterial(player, section, sectionData,
                construction, requiredQuantities);
        }

        foreach (string section in m_indices(selectedSections))
        {
            ret &&= member(requiredSections, section);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getSectionRepairMaterialRequirements(object player,
    string upgrade, string section, mapping sectionData, int repairPercent)
{
    mapping ret = 0;

    if (objectp(player) && stringp(upgrade) &&
        member(CastleComponents, upgrade) && stringp(section) &&
        intp(repairPercent) && repairPercent > 0 && repairPercent <= 100)
    {
        mapping construction =
            CastleComponents[upgrade]["construction"];
        mapping requiredQuantities = ([]);

        if (mappingp(construction) &&
            mappingp(construction["materials"]) &&
            member(construction["materials"], section) &&
            validSectionMaterial(player, section, sectionData, construction,
                requiredQuantities))
        {
            ret = ([]);
            foreach (string materialName, int required
                in requiredQuantities)
            {
                if (required > 0)
                {
                    ret[materialName] =
                        (required * repairPercent + 99) / 100;
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping constructionStorehouse(object player,
    string location)
{
    mapping ret = ([]);
    object service = getService("domain");

    if (objectp(player) && stringp(location) &&
        service->hasDomainStorehouse(player, location))
    {
        ret = service->getDomainStorehouse(player, location);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasMaterials(object player, string location,
    mapping requiredQuantities)
{
    int ret = objectp(player);
    mapping materialsOnHand = ([]);
    mapping storehouse = constructionStorehouse(player, location);
    mapping storedMaterials = mappingp(storehouse["inventory"]) ?
        storehouse["inventory"] : ([]);

    if (ret)
    {
        object *inventory = filter(deep_inventory(player),
            (: member(inherit_list($1), "/lib/items/material.c") > -1 :));

        foreach (object item in inventory)
        {
            string materialName = item->query("blueprint");
            if (stringp(materialName) &&
                member(requiredQuantities, materialName))
            {
                materialsOnHand[materialName] += item->query("quantity");
            }
        }

        foreach (string materialName, int required in requiredQuantities)
        {
            int available = intp(materialsOnHand[materialName]) ?
                materialsOnHand[materialName] : 0;
            if (intp(storedMaterials[materialName]) &&
                storedMaterials[materialName] > 0)
            {
                available += storedMaterials[materialName];
            }
            ret &&= available >= required;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping consumeConstructionMaterials(object player,
    string location, mapping requiredQuantities)
{
    mapping ret = 0;
    mapping consumption = 0;
    mapping storehouse = constructionStorehouse(player, location);
    mapping storedMaterials = mappingp(storehouse["inventory"]) ?
        storehouse["inventory"] + ([]) : ([]);
    mapping storehouseConsumption = ([]);
    int valid = hasMaterials(player, location, requiredQuantities);

    if (valid)
    {
        consumption = ([
            "original quantities": ([]),
            "removed items": ({})
        ]);

        foreach (string materialName, int required in requiredQuantities)
        {
            int remaining = required;
            object *inventory = filter(deep_inventory(player),
                (: objectp($1) &&
                    member(inherit_list($1), "/lib/items/material.c") > -1 &&
                    $1->query("blueprint") == $2 :), materialName);

            foreach (object item in inventory)
            {
                if (remaining > 0)
                {
                    int stack = item->query("quantity");
                    if (stack > 0)
                    {
                        int used = (stack < remaining) ? stack : remaining;
                        remaining -= used;
                        if (stack == used)
                        {
                            consumption["removed items"] += ({ item });
                        }
                        else
                        {
                            if (item->set("quantity", stack - used))
                            {
                                consumption["original quantities"][item] =
                                    stack;
                            }
                            else
                            {
                                valid = 0;
                            }
                        }
                    }
                }
            }
            if (remaining > 0 &&
                intp(storedMaterials[materialName]) &&
                storedMaterials[materialName] > 0)
            {
                int used = storedMaterials[materialName] < remaining ?
                    storedMaterials[materialName] : remaining;
                storedMaterials[materialName] -= used;
                storehouseConsumption[materialName] = used;
                remaining -= used;
                if (storedMaterials[materialName] <= 0)
                {
                    m_delete(storedMaterials, materialName);
                }
            }
            valid &&= (remaining == 0);
        }

        if (valid && sizeof(storehouseConsumption))
        {
            mapping originalStorehouse = storehouse + ([]);
            storehouse["inventory"] = storedMaterials;
            m_delete(storehouse, "capacity");
            m_delete(originalStorehouse, "capacity");
            valid = player->setDomainStorehouseInventoryForService(location,
                storehouse);
            if (valid)
            {
                consumption["original domain storehouse"] =
                    originalStorehouse;
                consumption["domain storehouse location"] = location;
            }
        }
    }
    if (valid)
    {
        ret = consumption;
    }
    else if (mappingp(consumption))
    {
        foreach (object item, int quantity
            in consumption["original quantities"])
        {
            if (objectp(item))
            {
                item->set("quantity", quantity);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int restoreConstructionMaterials(object player,
    mapping consumption)
{
    int ret = 1;
    if (mappingp(consumption) &&
        mappingp(consumption["original quantities"]))
    {
        foreach (object item, int quantity
            in consumption["original quantities"])
        {
            if (objectp(item))
            {
                ret &&= item->set("quantity", quantity) &&
                    item->query("quantity") == quantity;
            }
        }
    }
    if (mappingp(consumption) &&
        mappingp(consumption["original domain storehouse"]))
    {
        ret &&= objectp(player) &&
            function_exists("setDomainStorehouseInventoryForService",
                player) &&
            player->setDomainStorehouseInventoryForService(
                consumption["domain storehouse location"],
                consumption["original domain storehouse"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void destroyConsumedConstructionMaterials(
    mapping consumption)
{
    if (mappingp(consumption) && pointerp(consumption["removed items"]))
    {
        foreach (object item in consumption["removed items"])
        {
            if (objectp(item))
            {
                destruct(item);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping copyWorkerAssignments(mapping assignments)
{
    mapping ret = ([]);
    if (mappingp(assignments))
    {
        foreach (string workerType, mapping workers in assignments)
        {
            ret[workerType] = ([]);
            foreach (string workerKey, mapping selection in workers)
            {
                string rosterId = 0;
                object worker = mappingp(selection) ?
                    selection["object"] : 0;
                if (mappingp(selection) &&
                    stringp(selection["worker id"]))
                {
                    rosterId = selection["worker id"];
                }
                else if (objectp(worker) &&
                    function_exists("rosterId", worker))
                {
                    rosterId = worker->rosterId();
                }

                string assignmentKey = stringp(rosterId) ? rosterId :
                    workerKey;
                ret[workerType][assignmentKey] = ([
                    "worker name": mappingp(selection) &&
                        stringp(selection["worker name"]) ?
                        selection["worker name"] : workerKey
                ]);
                if (stringp(rosterId))
                {
                    ret[workerType][assignmentKey]["worker id"] = rosterId;
                }
                if (mappingp(selection) &&
                    member(selection, "temporary hire data"))
                {
                    ret[workerType][assignmentKey]["temporary hire data"] =
                        selection["temporary hire data"] + ([]);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void rollbackTemporaryHires(object player, string location,
    mapping addedWorkers)
{
    foreach (string rosterId, object worker in addedWorkers)
    {
        getService("domain")->removeHenchmanForPlayer(player, location,
            rosterId);
        if (objectp(worker))
        {
            destruct(worker);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int materializeTemporaryHireType(object player,
    string location, mapping workers, mapping addedWorkers)
{
    int ret = 1;
    mapping keyChanges = ([]);
    foreach (string workerKey, mapping selection in workers)
    {
        if (ret && member(selection, "temporary hire data"))
        {
            mapping workerData = selection["temporary hire data"] + ([]);
            object worker = player->addHenchman(location, workerData);
            if (objectp(worker))
            {
                string rosterId = worker->rosterId();
                selection["worker id"] = rosterId;
                selection["worker name"] = worker->short();
                keyChanges[workerKey] = rosterId;
                addedWorkers[rosterId] = worker;
            }
            else
            {
                ret = 0;
            }
        }
    }
    foreach (string oldKey, string rosterId in keyChanges)
    {
        mapping selection = workers[oldKey];
        m_delete(workers, oldKey);
        workers[rosterId] = selection;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int materializeTemporaryHires(object player, string location,
    mapping assignments)
{
    int ret = 1;
    mapping addedWorkers = ([]);
    foreach (string workerType, mapping workers in assignments)
    {
        ret &&= materializeTemporaryHireType(player, location, workers,
            addedWorkers);
    }
    if (!ret)
    {
        rollbackTemporaryHires(player, location, addedWorkers);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canBuildComponent(object player, string location,
    string element, string upgrade, mapping componentData)
{
    string requiredResearch =
        "/lib/instances/research/domains/construction/basicBuilding.c";
    int hasResearch = objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch);
    if (hasResearch && (element == "keep"))
    {
        string keepResearch =
            "/lib/instances/research/domains/construction/keeps/buildKeep.c";
        hasResearch = player->canApplyResearchBonus(keepResearch);
    }
    int ret = hasResearch && mappingp(componentData) &&
        member(componentData, "type") &&
        (componentData["type"] == element) &&
        member(componentData, "name") &&
        (componentData["name"] == upgrade);

    string holdingType = ret ? player->getDomainType(location) : 0;
    mapping construction = 0;
    mapping requiredQuantities = ([]);

    ret &&= stringp(holdingType) && member(CastleBlueprints, holdingType) &&
        member(CastleBlueprints[holdingType]["components"], element) &&
        member(CastleComponents, upgrade);

    if (ret)
    {
        construction = CastleComponents[upgrade]["construction"];
        ret = mappingp(construction) &&
            validSections(player, construction, componentData,
                requiredQuantities) &&
            hasMaterials(player, location, requiredQuantities) &&
            validWorkers(construction, componentData);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int canBuild(object player, string location,
    string type, string element, string upgrade, mapping componentData)
{
    int ret = member(Locations, location) &&
        (Locations[location]["type"] == type) &&
        member(CastleBlueprints, type) &&
        member(CastleBlueprints[type]["components"], element) &&
        member(CastleComponents, upgrade);

    if (ret && mappingp(componentData))
    {
        ret = canBuildComponent(player, location, element, upgrade,
            componentData);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs mapping build(object player, string location,
    string type, string element, string upgrade, mapping componentData)
{
    mapping ret = 0;

    if (canBuild(player, location, type, element, upgrade, componentData))
    {
        mapping requiredQuantities = ([]);
        mapping construction = CastleComponents[upgrade]["construction"];
        int started = 0;
        int duration = 0;

        validSections(player, construction, componentData,
            requiredQuantities);
        started = time();
        duration = getService("domain")->getConstructionDuration(
            componentData, CastleComponents[upgrade]["construction"]);
        ret = ([
            "name": upgrade,
            "construction started": started,
            "construction duration": duration,
            "construction completion": started + duration,
            "required materials": requiredQuantities
        ]);

        if (mappingp(componentData))
        {
            ret["selected sections"] =
                componentData["selected sections"] + ([]);
            ret["assigned workers"] =
                copyWorkerAssignments(componentData["assigned workers"]);

            if (!materializeTemporaryHires(player, location,
                ret["assigned workers"]))
            {
                ret = 0;
            }
        }
    }
    return ret;
}
