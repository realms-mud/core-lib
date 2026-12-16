//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/vehicle-management-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int hasPendingJourney(object user)
{
    mapping journey = objectp(user) ?
        getService("travel")->getPendingJourney(user) : ([]);
    return mappingp(journey) && sizeof(journey);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int vehicleLockedByDispatch(object user, object vehicle)
{
    return objectp(user) && objectp(vehicle) &&
        getService("holdingFleetDispatch")->
            isVehicleLockedForDispatch(user, vehicle);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping buildRepairEntries(object user,
    object *vehicles, int counter, int journeyPending)
{
    mapping ret = ([]);
    object *damaged = filter(vehicles,
        (: objectp($1) &&
            $1->getCurrentStructure() < $1->getMaxStructure() :));

    foreach (object vehicle in damaged)
    {
        if (objectp(vehicle))
        {
            string vehicleName = vehicle->query("name") ||
                "Unknown Vehicle";
            int current = vehicle->getCurrentStructure();
            int max = vehicle->getMaxStructure();
            int repairCost = (max - current) * 5;
            ret[to_string(counter++)] = ([
                "name": sprintf("Repair %s (%d/%d, %d gold)",
                    vehicleName, current, max, repairCost),
                "type": "repair",
                "vehicle": vehicle,
                "cost": repairCost,
                "description": sprintf("Repair %s to full "
                    "structure. Cost: %d gold.\n",
                    vehicleName, repairCost),
                "canShow": !journeyPending &&
                    !vehicleLockedByDispatch(user, vehicle) &&
                    (getService("trading")->getTradingCash(user) >=
                        repairCost)
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping buildSellEntries(object *vehicles, int counter,
    int journeyPending, object user)
{
    mapping ret = ([]);
    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle))
        {
            string vehicleName = vehicle->query("name") ||
                "Unknown Vehicle";
            mapping blueprint = vehicle->getBlueprint();
            int sellPrice = mappingp(blueprint) &&
                member(blueprint, "cost") ? blueprint["cost"] / 2 : 0;
            int hasCargo = vehicle->getUsedSpace() > 0;
            ret[to_string(counter++)] = ([
                "name": sprintf("Sell %s (%d gold)",
                    vehicleName, sellPrice),
                "type": "sell",
                "vehicle": vehicle,
                "sell price": sellPrice,
                "description": sprintf("Sell %s for %d gold "
                    "(half purchase price).%s\n", vehicleName,
                    sellPrice,
                    hasCargo ? " Must unload cargo first." : ""),
                "canShow": !hasCargo && !journeyPending &&
                    !vehicleLockedByDispatch(user, vehicle)
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping buildManagementEntries(object *vehicles,
    int counter, int journeyPending, object user)
{
    mapping ret = ([]);
    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle))
        {
            string name = vehicle->query("name") || "Unknown Vehicle";
            string type = vehicle->query("vehicle type") || "unknown";
            ret[to_string(counter++)] = ([
                "name": sprintf("Manage %s", name),
                "type": "manage",
                "vehicle": vehicle,
                "description": sprintf("Manage this %s - enhance "
                    "components, assign crew, and configure "
                    "settings.\n", type),
                "canShow": !journeyPending &&
                    !vehicleLockedByDispatch(user, vehicle)
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping buildMainVehicleEntries(object user,
    object *vehicles, int journeyPending, int counter)
{
    mapping ret = ([
        to_string(counter++): ([
            "name": "Purchase New Vehicle",
            "type": "purchase",
            "description": "Browse and purchase new vehicles "
                "for your fleet.\n",
            "selector": "vehiclePurchase",
            "canShow": !journeyPending
        ])
    ]);

    if (sizeof(vehicles))
    {
        ret[to_string(counter++)] = ([
            "name": "View Vehicle Fleet",
            "type": "view",
            "description": "Display detailed information about "
                "your vehicle fleet.\n",
            "canShow": 1
        ]);
        mapping management = buildManagementEntries(vehicles, counter,
            journeyPending, user);
        ret += management;
        counter += sizeof(management);
        mapping repairs = buildRepairEntries(user, vehicles, counter,
            journeyPending);
        ret += repairs;
        counter += sizeof(repairs);
        ret += buildSellEntries(vehicles, counter, journeyPending, user);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void addHullMenuEntries(mapping ret, object user,
    string location, int journeyPending, int counter)
{
    object hullService = getService("vehicleHull");
    object yard = objectp(hullService) ?
        hullService->findEligibleVehicleConstructionYard(user) : 0;
    if (objectp(yard))
    {
        ret[to_string(counter++)] = ([
            "name": "Commission a Hull",
            "type": "hull fabrication",
            "yard": yard,
            "description": "Review requirements and commission a hull "
                "at this yard.\n",
            "canShow": 1
        ]);
    }
    mapping projects = function_exists(
        "getHullConstructionProjects", user) ?
        user->getHullConstructionProjects(location) : ([]);
    if (mappingp(projects) && sizeof(projects))
    {
        ret[to_string(counter)] = ([
            "name": "View Hull Construction Projects",
            "type": "hull projects",
            "yard": yard,
            "description": "Review hull fabrication status and completion "
                "time.\n",
            "canShow": !journeyPending
        ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hullMenuStartCounter(object *vehicles)
{
    int ret = 2;
    if (sizeof(vehicles))
    {
        ret++;
        foreach (object vehicle in vehicles)
        {
            if (objectp(vehicle))
            {
                ret++;
                if (vehicle->getCurrentStructure() <
                    vehicle->getMaxStructure())
                {
                    ret++;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getVehicleMenu(object user, string location)
{
    mapping ret = ([]);
    if (objectp(user))
    {
        int journeyPending = hasPendingJourney(user);
        object *vehicles = user->getVehiclesAtLocation(location);
        ret = buildMainVehicleEntries(user, vehicles, journeyPending, 1);
        int counter = hullMenuStartCounter(vehicles);
        addHullMenuEntries(ret, user, location, journeyPending, counter);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping purchaseMenuEntry(object user, string type,
    mapping blueprint)
{
    int canPurchase = member(blueprint, "prerequisites") ?
        checkPrerequisites(user, blueprint["prerequisites"]) : 1;
    string costDisplay = sprintf(" (%d gold)", blueprint["cost"]);
    if (getService("trading")->getTradingCash(user) < blueprint["cost"])
    {
        costDisplay += " [insufficient funds]";
    }
    return ([
        "name": blueprint["display name"] + costDisplay,
        "type": "purchase",
        "vehicle type": type,
        "cost": blueprint["cost"],
        "description": sprintf("%s\n\nCost: %d gold\n"
            "Capacity: %d units\nCrew Required: %d\n"
            "Speed: %d\nStructure: %d\nProtection: %d\n",
            blueprint["default description"], blueprint["cost"],
            blueprint["capacity"], blueprint["crew required"],
            blueprint["base speed"], blueprint["structure"],
            blueprint["protection"]),
        "canShow": canPurchase
    ]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPurchaseMenu(object user, string location,
    string vehicleType)
{
    mapping ret = ([]);
    object vehicleManagement = getService("vehicleManagement");
    if (objectp(user))
    {
        string *availableTypes =
            getService("vehicle")->queryAllVehicleTypes();
        int counter = 1;
        foreach (string type in availableTypes)
        {
            mapping blueprint =
                getService("vehicle")->queryVehicleBlueprint(type);
            if (sizeof(blueprint) && objectp(vehicleManagement) &&
                vehicleManagement->isVehicleTypeAllowedAtLocation(user,
                    type, location))
            {
                ret[to_string(counter++)] =
                    purchaseMenuEntry(user, type, blueprint);
            }
        }
    }
    return ret;
}
