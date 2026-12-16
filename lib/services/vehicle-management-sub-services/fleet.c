//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/vehicle-management-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask string vehicleStatLine(string label, int value,
    string colorConfig, object configService)
{
    return configService->decorate(
        sprintf("    %-25s", sprintf("%s: %d", label, value)),
        "value", "player domains", colorConfig);
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *optionalVehicleStatLine(mapping bonuses,
    string key, string label, string colorConfig, object configService)
{
    string *ret = ({});
    if (member(bonuses, key) && bonuses[key] > 0)
    {
        ret = ({ vehicleStatLine(label, bonuses[key], colorConfig,
            configService) });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *getVehicleStatsLines(object user, object vehicle,
    mapping blueprint)
{
    string color = user->colorConfiguration();
    object configService = getService("configuration");
    mapping bonuses = vehicle->getVehicleBonuses();
    string *ret = ({
        configService->decorate(sprintf("%-29s", "Stats:"),
            "heading", "player domains", color),
        vehicleStatLine("Capacity", bonuses["capacity"] || 0,
            color, configService),
        vehicleStatLine("Speed", bonuses["speed"] || 0,
            color, configService),
        vehicleStatLine("Structure", bonuses["structure"] || 0,
            color, configService),
        vehicleStatLine("Protection", bonuses["protection"] || 0,
            color, configService)
    });
    ret += optionalVehicleStatLine(bonuses, "weapon slots", "Weapon slots",
        color, configService);
    ret += optionalVehicleStatLine(bonuses, "defense slots", "Defense slots",
        color, configService);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int *crewSlotCounts(mapping slots, mapping currentCrew)
{
    int *ret = ({ 0, 0 });
    foreach (string slot in m_indices(slots))
    {
        if (slots[slot] == "henchman")
        {
            ret[0]++;
            if (member(currentCrew, slot))
            {
                ret[1]++;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string formatCrewCount(int assigned, int total,
    string colorConfig, object configService)
{
    return configService->decorate(sprintf("    %-17s - ", "Henchman"),
        "worker", "player domains", colorConfig) +
        configService->decorate(sprintf("%2d", assigned),
            assigned ? "value" : "incomplete", "player domains",
            colorConfig) +
        configService->decorate("/", "heading", "player domains",
            colorConfig) +
        configService->decorate(sprintf("%-2d", total),
            "total", "player domains", colorConfig);
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *getCrewInfoLines(object user, object vehicle,
    mapping slots)
{
    string *ret = ({});
    string color = user->colorConfiguration();
    object configService = getService("configuration");
    int *crewCounts = crewSlotCounts(slots, vehicle->getCrew());
    if (crewCounts[0])
    {
        ret += ({
            configService->decorate(sprintf("%-29s", ""),
                "heading", "player domains", color),
            configService->decorate(sprintf("%-29s", "Crew:"),
                "heading", "player domains", color),
            formatCrewCount(crewCounts[1], crewCounts[0], color,
                configService)
        });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *getVehicleInfo(object user, object vehicle)
{
    string *ret = ({});
    if (objectp(user) && objectp(vehicle))
    {
        string type = vehicle->query("vehicle type");
        mapping blueprint =
            getService("vehicle")->queryVehicleBlueprint(type);
        ret = getVehicleStatsLines(user, vehicle,
            blueprint["slots"] || ([])) +
            getCrewInfoLines(user, vehicle, blueprint["slots"] || ([]));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object createVehicle(string vehicleType, string location)
{
    object ret = 0;
    mapping blueprint =
        getService("vehicle")->queryVehicleBlueprint(vehicleType);
    if (sizeof(blueprint))
    {
        ret = clone_object("/lib/items/vehicle.c");
        ret->set("vehicle type", vehicleType);
        ret->setLocation(location);
        ret->initializeVehicle(blueprint);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int discardVehicleCargo(object user, object vehicle,
    string location, string item, mixed quantity)
{
    int ret = 0;
    int reconnectRequired = objectp(user) &&
        function_exists("personalWarehouseTransferNeedsReconnect", user) &&
        user->personalWarehouseTransferNeedsReconnect();

    if (objectp(user) && objectp(vehicle) && stringp(item) &&
        sizeof(item) && intp(quantity) && quantity > 0 &&
        vehicleBelongsToUserAtLocation(user, vehicle, location) &&
        !reconnectRequired &&
        function_exists("persistPlayerState", user) &&
        vehicle->getCargoQuantity(item) >= quantity)
    {
        int originalQuantity = vehicle->getCargoQuantity(item);
        ret = vehicle->removeCargo(item, quantity) &&
            vehicle->getCargoQuantity(item) ==
                originalQuantity - quantity;
        if (ret)
        {
            int saved = 0;
            mixed failure = catch(saved = user->persistPlayerState(({}));
                nolog);
            if (failure || !saved)
            {
                if (!vehicle->addCargo(item, quantity))
                {
                    raise_error("Could not restore discarded vehicle cargo "
                        "after a failed save.\n");
                }
                ret = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping hireConstructionWorker(object user, string location,
    string workerType, int duration)
{
    mapping ret = ([
        "success": 0,
        "reason": "The worker could not be hired."
    ]);
    int cost = 500 + (duration / 2);
    int reconnectRequired = objectp(user) &&
        function_exists("personalWarehouseTransferNeedsReconnect", user) &&
        user->personalWarehouseTransferNeedsReconnect();

    if (reconnectRequired)
    {
        ret["reason"] =
            "The previous save has an uncertain result. Reconnect before "
            "hiring another worker.";
    }
    else if (objectp(user) && stringp(location) && sizeof(location) &&
        stringp(workerType) && sizeof(workerType) &&
        intp(duration) && duration >= 0 &&
        getService("domain")->isValidHenchmanType(workerType) &&
        getService("trading")->getTradingCash(user) >= cost &&
        function_exists("persistPlayerState", user) &&
        function_exists("addCash", user) &&
        function_exists("addHenchman", user))
    {
        object domain = getService("domain");
        mapping workerData = domain->getRandomHenchman(workerType,
            "apprentice", cost, duration);

        if (mappingp(workerData) && sizeof(workerData))
        {
            m_delete(workerData, "cost");
            object worker = user->addHenchman(location, workerData);

            if (objectp(worker))
            {
                user->addCash(-cost);
                int saved = 0;
                mixed failure = catch(
                    saved = user->persistPlayerState(({})); nolog);
                if (failure || !saved)
                {
                    user->addCash(cost);
                    string rosterId = worker->rosterId();
                    if (!domain->removeHenchmanForPlayer(user, location,
                        rosterId))
                    {
                        raise_error("Could not roll back a failed "
                            "construction worker hire.\n");
                    }
                    destruct(worker);
                    ret["reason"] =
                        "The hire could not be saved; no charge was kept.";
                }
                else
                {
                    ret = ([
                        "success": 1,
                        "worker": worker,
                        "cost": cost,
                        "reason": ""
                    ]);
                    catch(user->notifyCustomEvent(
                        "onDomainHenchmanHired"); nolog);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string vehicleEfficiencyColor(int efficiency)
{
    string ret = "data";
    if (efficiency < 60)
    {
        ret = "failure";
    }
    else if (efficiency < 80)
    {
        ret = "warning";
    }
    else if (efficiency >= 95)
    {
        ret = "success";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string displayFleetVehicle(object vehicle,
    string colorConfig, object configService)
{
    string name = vehicle->query("name") || "Unknown Vehicle";
    string type = vehicle->query("vehicle type") || "unknown";
    int capacity = vehicle->getCapacity();
    int usedSpace = vehicle->getUsedSpace();
    int efficiency = vehicle->getCrewEfficiency();
    string ret = "\n" + configService->decorate(name,
        "field header", "vehicle", colorConfig) +
        configService->decorate(sprintf(" (%s)", type),
            "data", "vehicle", colorConfig) + "\n";
    ret += configService->decorate("  Capacity: ",
        "field header", "vehicle", colorConfig) +
        configService->decorate(sprintf("%d/%d units", usedSpace, capacity),
            "data", "vehicle", colorConfig) + "\n";
    ret += configService->decorate("  Crew Efficiency: ",
        "field header", "vehicle", colorConfig) +
        configService->decorate(sprintf("%d%%", efficiency),
            vehicleEfficiencyColor(efficiency), "vehicle", colorConfig) +
        "\n";
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string displayVehicleFleet(object user, string location)
{
    string ret = "No vehicles available.";
    string color = objectp(user) ? user->colorConfiguration() : "none";
    object configService = getService("configuration");
    if (objectp(configService) && objectp(user))
    {
        object *vehicles = user->getVehiclesAtLocation(location);
        if (sizeof(vehicles))
        {
            ret = configService->decorate("=== Vehicle Fleet ===",
                "header", "vehicle", color) + "\n";
            foreach (object vehicle in vehicles)
            {
                if (objectp(vehicle))
                {
                    ret += displayFleetVehicle(vehicle, color,
                        configService);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int vehiclePurchaseAllowed(object user, mapping blueprint)
{
    return mappingp(blueprint) && sizeof(blueprint) &&
        member(blueprint, "cost") && intp(blueprint["cost"]) &&
        blueprint["cost"] > 0 &&
        (!member(blueprint, "prerequisites") ||
            checkPrerequisites(user, blueprint["prerequisites"])) &&
        getService("trading")->getTradingCash(user) >= blueprint["cost"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask int holdingHasRouteType(object user, string location,
    string routeType)
{
    int ret = 0;
    object trading = getService("trading");
    object domain = getService("domain");
    mapping holding = objectp(domain) ?
        domain->getPlayerHolding(user, location) : 0;
    string entryPoint = mappingp(holding) ? holding["entry point"] : 0;
    if (objectp(trading) && stringp(entryPoint) &&
        function_exists("getAvailablePorts", trading))
    {
        object *ports = trading->getAvailablePorts();
        foreach (object port in ports)
        {
            if (objectp(port) &&
                function_exists("getPortAnchor", port) &&
                lower_case(port->getPortAnchor()) == lower_case(entryPoint) &&
                function_exists("getTradeRoutes", port))
            {
                mapping routes = port->getTradeRoutes();
                if (mappingp(routes))
                {
                    foreach (string destination, mapping route in routes)
                    {
                        if (mappingp(route) &&
                            route["type"] == routeType)
                        {
                            ret = 1;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isVehicleTypeAllowedAtLocation(object user,
    string vehicleType, string location)
{
    int ret = 0;
    mapping blueprint = getService("vehicle")->queryVehicleBlueprint(
        vehicleType);

    if (objectp(user) && mappingp(blueprint) && sizeof(blueprint) &&
        stringp(location) && sizeof(location))
    {
        ret = 1;
        if (function_exists("getPlayerHoldingLocations", user) &&
            member(user->getPlayerHoldingLocations(), location) > -1)
        {
            ret = member(blueprint, "route type") &&
                (blueprint["route type"] == "overland" ||
                    holdingHasRouteType(user, location,
                        blueprint["route type"]));
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int vehiclePurchaseAllowedAtLocation(object user,
    string vehicleType, string location, mapping blueprint)
{
    return vehiclePurchaseAllowed(user, blueprint) &&
        isVehicleTypeAllowedAtLocation(user, vehicleType, location);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int purchaseValidatedVehicle(object user,
    string vehicleType, string location, mapping blueprint)
{
    int ret = 0;
    object vehicle = user->addVehicle(vehicleType, location);
    if (objectp(vehicle))
    {
        if (vehicle->query("vehicle type") == vehicleType &&
            vehicle->getLocation() == location)
        {
            vehicle->initializeVehicle(blueprint);
        }
        if (vehicle->query("vehicle type") == vehicleType &&
            vehicle->getLocation() == location &&
            mappingp(vehicle->getBlueprint()) &&
            sizeof(vehicle->getBlueprint()))
        {
            user->addCash(-blueprint["cost"]);
            catch(user->notifyCustomEvent("onVehiclePurchased"); nolog);
            ret = 1;
        }
        else
        {
            user->removeVehicle(vehicle);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int purchaseVehicle(object user, string vehicleType,
    string location)
{
    int ret = 0;
    if (objectp(user) && stringp(vehicleType) && stringp(location))
    {
        mapping blueprint =
            getService("vehicle")->queryVehicleBlueprint(vehicleType);
        if (vehiclePurchaseAllowedAtLocation(user, vehicleType, location,
            blueprint))
        {
            ret = purchaseValidatedVehicle(user, vehicleType, location,
                blueprint);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int repairVehicle(object user, object vehicle,
    string location)
{
    int ret = 0;
    if (vehicleBelongsToUserAtLocation(user, vehicle, location))
    {
        int repairAmount = vehicle->getMaxStructure() -
            vehicle->getCurrentStructure();
        int cost = repairAmount * 5;
        if (repairAmount > 0 && cost > 0 &&
            getService("trading")->getTradingCash(user) >= cost &&
            vehicle->repair(repairAmount) == repairAmount)
        {
            user->addCash(-cost);
            ret = 1;
        }
    }
    return ret;
}
