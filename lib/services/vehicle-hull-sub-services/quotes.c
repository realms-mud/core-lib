//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/vehicle-hull-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask mapping emptyHullQuote(string blueprintId, string location)
{
    return ([
        "blueprint": blueprintId,
        "quote only": 1,
        "committable": 0,
        "requirements met": 0,
        "materials": ([]),
        "workers": ([]),
        "duration": 0,
        "yard type": "",
        "yard location": location,
        "yard slot": "not reserved",
        "blueprint capacity": 0,
        "crew required": 0,
        "fitted state": "unfitted hull; not fleet usable",
        "blockers": ({})
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask void addHullQuoteMetadata(object user, mapping result,
    mapping blueprint, mapping construction)
{
    mapping materials = member(blueprint, "crafting materials") &&
        mappingp(blueprint["crafting materials"]) ?
        blueprint["crafting materials"] : ([]);
    mapping workers = member(construction, "workers") &&
        mappingp(construction["workers"]) ?
        construction["workers"] : ([]);

    result["materials"] = materials + ([]);
    result["workers"] = workers + ([]);
    result["duration"] =
        hullConstructionDuration(user, blueprint, construction);
    result["yard type"] = member(construction, "yard type") ?
        construction["yard type"] : "";
    result["blueprint capacity"] = member(blueprint, "capacity") ?
        blueprint["capacity"] : 0;
    result["crew required"] = member(blueprint, "crew required") ?
        blueprint["crew required"] : 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *hullRecipeBlockers(mapping materials,
    mapping workers, mapping result)
{
    string *ret = ({});
    if (!sizeof(materials))
    {
        ret += ({ "missing hull material recipe" });
    }
    if (!sizeof(workers))
    {
        ret += ({ "missing hull worker requirements" });
    }
    if (!intp(result["duration"]) || result["duration"] <= 0)
    {
        ret += ({ "missing positive hull build duration" });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *hullYardBlockers(object yard, string yardType)
{
    string *ret = ({});
    if (!stringp(yardType) || !sizeof(yardType) || !objectp(yard) ||
        !function_exists("queryVehicleConstructionYardType", yard) ||
        yard->queryVehicleConstructionYardType() != yardType)
    {
        ret += ({ "ineligible or unidentified yard" });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *hullBlueprintBlockers(object user,
    string blueprintId, object yard, string location,
    mapping availableMaterials, mapping assignedWorkers, mapping result,
    mapping blueprint)
{
    string *ret = ({});
    if (!objectp(user))
    {
        ret += ({ "missing character" });
    }
    if (!mappingp(blueprint) || !sizeof(blueprint))
    {
        ret += ({ "unknown hull blueprint ID" });
    }
    else if (!member(blueprint, "hull construction") ||
        !mappingp(blueprint["hull construction"]))
    {
        string reason = stringp(
            blueprint["hull construction unavailable reason"]) ?
            blueprint["hull construction unavailable reason"] :
            "Hull blueprint is not enabled for fabrication";
        ret += ({ reason });
    }
    else
    {
        mapping construction = blueprint["hull construction"];
        mapping materials = member(blueprint, "crafting materials") &&
            mappingp(blueprint["crafting materials"]) ?
            blueprint["crafting materials"] : ([]);
        mapping workers = member(construction, "workers") &&
            mappingp(construction["workers"]) ?
            construction["workers"] : ([]);
        addHullQuoteMetadata(user, result, blueprint, construction);
        ret += hullRecipeBlockers(materials, workers, result);
        ret += hullYardBlockers(yard, result["yard type"]);
        ret += validateHullMaterials(materials, availableMaterials);
        ret += validateHullWorkers(user, location, workers, assignedWorkers);
        if (member(blueprint, "prerequisites") &&
            mappingp(blueprint["prerequisites"]))
        {
            ret += validateHullPrerequisites(user,
                blueprint["prerequisites"]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getHullConstructionQuote(object user,
    string blueprintId, object yard, string location,
    mapping availableMaterials, mapping assignedWorkers)
{
    mapping result = emptyHullQuote(blueprintId, location);
    mapping blueprint = stringp(blueprintId) ?
        getService("vehicle")->queryVehicleBlueprint(blueprintId) : ([]);
    string *blockers = hullBlueprintBlockers(user, blueprintId, yard,
        location, availableMaterials, assignedWorkers, result, blueprint);

    result["blockers"] = blockers;
    result["requirements met"] = !sizeof(blockers);
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getHullConstructionQuoteForYard(object user,
    string blueprintId, object yard, string location)
{
    mapping workers = ([]);
    mapping blueprint = stringp(blueprintId) ?
        getService("vehicle")->queryVehicleBlueprint(blueprintId) : ([]);
    if (mappingp(blueprint) &&
        mappingp(blueprint["hull construction"]) &&
        mappingp(blueprint["hull construction"]["workers"]))
    {
        workers = availableHullWorkers(user, location,
            blueprint["hull construction"]["workers"]);
    }
    return getHullConstructionQuote(user, blueprintId, yard, location,
        availableHullMaterials(user, location), workers);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping existingHullCommission(mapping existing,
    string blueprintId, string location)
{
    mapping ret = ([ "success": 0, "project": ([]), "quote": ([]) ]);
    if (mappingp(existing) && sizeof(existing) &&
        existing["blueprint"] == blueprintId &&
        existing["location"] == location)
    {
        ret["success"] = 1;
        ret["project"] = existing;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping failedHullCommission(object user, object yard)
{
    return ([
        "requirements met": 0,
        "blockers": ({
            yardIsAvailableToUser(user, yard) ?
                "yard location does not match your current port" :
                "yard is no longer accessible"
        })
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping quoteAndCommissionHull(object user,
    string blueprintId, object yard, string location, string requestId,
    mapping workers)
{
    mapping ret = ([ "success": 0, "project": ([]), "quote": ([]) ]);
    mapping quote = getHullConstructionQuote(user, blueprintId, yard,
        location, availableHullMaterials(user, location), workers);
    ret["quote"] = quote;
    if (quote["requirements met"] && objectp(user) &&
        function_exists("updateHullConstructionProject", user))
    {
        user->initializeTrader();
        int commissioned = getService("vehicleHull")->
            beginHullConstructionProject(user, requestId, blueprintId,
                quote["yard type"], location, quote["duration"],
                quote["materials"], workers);
        if (commissioned)
        {
            ret["success"] = 1;
            ret["project"] = user->getHullConstructionProject(requestId);
        }
        else
        {
            quote["requirements met"] = 0;
            quote["blockers"] += ({
                "materials or workers changed before reservation"
            });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping commissionHull(object user, string blueprintId,
    object yard, string location, string requestId)
{
    mapping existing = objectp(user) &&
        function_exists("getHullConstructionProject", user) ?
        user->getHullConstructionProject(requestId) : ([]);
    mapping blueprint = stringp(blueprintId) ?
        getService("vehicle")->queryVehicleBlueprint(blueprintId) : ([]);
    mapping construction = mappingp(blueprint) ?
        blueprint["hull construction"] : ([]);
    mapping workers = mappingp(construction) &&
        mappingp(construction["workers"]) ?
        availableHullWorkers(user, location, construction["workers"]) : ([]);
    int hasExisting = mappingp(existing) && sizeof(existing);
    mapping ret = existingHullCommission(existing, blueprintId, location);

    if (!hasExisting)
    {
        if (yardIsAvailableToUser(user, yard) &&
            function_exists("getCurrentLocation", user) &&
            user->getCurrentLocation() == location)
        {
            ret = quoteAndCommissionHull(user, blueprintId, yard, location,
                requestId, workers);
        }
        else
        {
            ret["quote"] = failedHullCommission(user, yard);
        }
    }
    return ret;
}
