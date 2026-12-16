//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyTraderPersistenceValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyTraderPersistenceValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyTraderPersistenceValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasTradingState(mapping state)
{
    return mappingp(state) &&
        (sizeof(state["company"]) || sizeof(state["location"]) ||
            state["experience"] || sizeof(state["vehicles"]) ||
            sizeof(state["trade runs"]));
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping defaultTradingCompany()
{
    return ([
        "firm name": "",
        "cash": 0,
        "bank": 0,
        "debt": 0,
        "starting choice": 0,
        "reputation": 0,
        "license level": 1,
        "warehouses": ([]),
        "active contracts": ([]),
        "hull projects": ([]),
        "journey": ([]),
        "travel encounter cooldowns": ([]),
        "holding fleet dispatches": ([]),
        "recurring local market orders": ([]),
        "personal warehouse transfer receipts": ([]),
        "personal warehouse transfer receipt order": ({}),
        "pending personal warehouse transfer": ([]),
        "bank transaction receipts": ([]),
        "bank transaction receipt order": ({}),
        "pending bank transaction": ([])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed *serializeVehicles(object *ownedVehicles)
{
    mixed *ret = ({});
    int vehicleIndex = 0;
    foreach (object vehicle in ownedVehicles)
    {
        if (objectp(vehicle))
        {
            string vehicleId = sprintf("vehicle-%d", vehicleIndex++);
            mapping crew = vehicle->getCrew();
            foreach (string role, mixed crewId in crew)
            {
                if (!stringp(crewId) || !sizeof(crewId))
                {
                    raise_error(sprintf("Trading vehicle %s has a "
                        "crew member without a persistent ID.\n",
                        vehicleId));
                }
            }
            string itemData = vehicle->query("all");
            if (!stringp(itemData))
            {
                raise_error(sprintf("Could not serialize trading vehicle "
                    "%s.\n", vehicleId));
            }
            ret += ({ ([
                "id": vehicleId,
                "item data": itemData,
                "current structure": vehicle->getCurrentStructure()
            ]) });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping serializeTradeRuns(mapping assignments,
    object *ownedVehicles)
{
    mapping ret = ([]);
    foreach (string runId in m_indices(assignments))
    {
        int vehicleIndex = member(ownedVehicles, assignments[runId]);
        if (vehicleIndex >= 0)
        {
            ret[runId] = sprintf("vehicle-%d", vehicleIndex);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void validateVehicleCrew(object user,
    object *ownedVehicles)
{
    mapping reconciliation =
        getService("vehicleManagement")->reconcileVehicleCrew(
            user, ownedVehicles);

    if (!mappingp(reconciliation) || !reconciliation["success"])
    {
        raise_error(sprintf("Trading vehicle crew could not be "
            "reconciled before saving: %O\n",
            mappingp(reconciliation) ? reconciliation["issues"] : 0));
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping serializeTrader(object user)
{
    mapping ret = ([]);
    mapping state = objectp(user) ?
        user->getTraderStateForPersistence() : 0;

    if (hasTradingState(state))
    {
        object *ownedVehicles = filter(state["vehicles"],
            (: objectp($1) :));
        validateVehicleCrew(user, ownedVehicles);
        ret["trader"] = ([
            "record version": 2,
            "company": copyTraderPersistenceValue(
                sizeof(state["company"]) ? state["company"] :
                    defaultTradingCompany()),
            "location": state["location"],
            "experience": state["experience"],
            "last interest calculation":
                state["last interest calculation"],
            "last interest calculation year":
                state["last interest calculation year"],
            "vehicles": serializeVehicles(ownedVehicles),
            "trade runs": serializeTradeRuns(state["trade runs"],
                ownedVehicles)
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validRecurringLocalMarketOrders(mapping orders)
{
    int ret = mappingp(orders) && sizeof(orders) <= 16;
    if (ret)
    {
        foreach (string orderId, mapping order in orders)
        {
            ret = stringp(orderId) && sizeof(orderId) > 0 &&
                sizeof(orderId) <= 80 && mappingp(order) &&
                stringp(order["port"]) && sizeof(order["port"]) > 0 &&
                sizeof(order["port"]) <= 128 &&
                stringp(order["commodity"]) &&
                sizeof(order["commodity"]) > 0 &&
                sizeof(order["commodity"]) <= 256 &&
                member(({ "buy", "sell" }), order["action"]) >= 0 &&
                intp(order["quantity"]) && order["quantity"] > 0 &&
                order["quantity"] <= 100 && intp(order["cadence"]) &&
                order["cadence"] >= 60 &&
                order["cadence"] <= 604800 &&
                intp(order["next execution"]) &&
                order["next execution"] >= 0 &&
                intp(order["unit price limit"]) &&
                order["unit price limit"] > 0 &&
                intp(order["total spend cap"]) &&
                (order["action"] == "buy" ?
                    order["total spend cap"] > 0 :
                    order["total spend cap"] == 0) &&
                intp(order["spent"]) && order["spent"] >= 0 &&
                (order["action"] == "buy" ?
                    order["spent"] <= order["total spend cap"] :
                    order["spent"] == 0) &&
                intp(order["reserve stock"]) &&
                order["reserve stock"] >= 0 &&
                order["reserve stock"] <= 1000000 &&
                member(({ "all-or-nothing", "allow-partial" }),
                    order["partial policy"]) >= 0 &&
                member(({ "active", "paused" }), order["status"]) >= 0 &&
                (!member(order, "last result") ||
                    (stringp(order["last result"]) &&
                        sizeof(order["last result"]) <= 512)) &&
                (!member(order, "last operation id") ||
                    (stringp(order["last operation id"]) &&
                        sizeof(order["last operation id"]) <= 512));
            if (!ret)
            {
                break;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validTravelEncounterCooldowns(mapping cooldowns)
{
    int ret = mappingp(cooldowns) && sizeof(cooldowns) <= 32;

    if (ret)
    {
        foreach (mixed key, mixed expiry in cooldowns)
        {
            ret = stringp(key) && sizeof(key) > 0 && sizeof(key) <= 192 &&
                intp(expiry) && expiry >= 0;
            if (!ret)
            {
                break;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string validateSnapshot(mapping snapshot, int recordVersion)
{
    string ret = "";
    mapping company = snapshot["company"];
    if ((recordVersion != 1 && recordVersion != 2) ||
        !mappingp(company) ||
        !stringp(company["firm name"]) ||
        !intp(company["cash"]) ||
        !intp(company["bank"]) ||
        !intp(company["debt"]) ||
        !intp(company["starting choice"]) ||
        !intp(company["reputation"]) ||
        !intp(company["license level"]) ||
        !mappingp(company["warehouses"]) ||
        !mappingp(company["active contracts"]) ||
        (member(company, "hull projects") &&
            !mappingp(company["hull projects"])) ||
        (member(company, "journey") &&
            !mappingp(company["journey"])) ||
        (member(company, "travel encounter cooldowns") &&
            !validTravelEncounterCooldowns(
                company["travel encounter cooldowns"])) ||
        (member(company, "holding fleet dispatches") &&
            !mappingp(company["holding fleet dispatches"])) ||
        (member(company, "recurring local market orders") &&
            !validRecurringLocalMarketOrders(
                company["recurring local market orders"])) ||
        (member(company, "personal warehouse transfer receipts") &&
            !mappingp(company["personal warehouse transfer receipts"])) ||
        (member(company, "personal warehouse transfer receipt order") &&
            !pointerp(
                company["personal warehouse transfer receipt order"])) ||
        (member(company, "pending personal warehouse transfer") &&
            !mappingp(company["pending personal warehouse transfer"])) ||
        (member(company, "bank transaction receipts") &&
            !mappingp(company["bank transaction receipts"])) ||
        (member(company, "bank transaction receipt order") &&
            !pointerp(company["bank transaction receipt order"])) ||
        (member(company, "pending bank transaction") &&
            !mappingp(company["pending bank transaction"])) ||
        !stringp(snapshot["location"]) ||
        !intp(snapshot["experience"]) ||
        !intp(snapshot["last interest calculation"]) ||
        (recordVersion == 2 &&
            !intp(snapshot["last interest calculation year"])) ||
        !pointerp(snapshot["vehicles"]) ||
        !mappingp(snapshot["trade runs"]))
    {
        ret = "Invalid saved trading state.";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed configureRestoredVehicle(object vehicle,
    mapping record)
{
    mixed ret = catch(vehicle->set("all", record["item data"]); nolog);
    mapping blueprint = ([]);
    int maximumStructure = 0;
    if (!ret)
    {
        ret = catch(blueprint = vehicle->getBlueprint(); nolog);
    }
    if (!ret)
    {
        ret = catch(maximumStructure =
            vehicle->getMaxStructure(); nolog);
    }
    if (!ret && (!mappingp(blueprint) || !sizeof(blueprint) ||
        record["current structure"] > maximumStructure))
    {
        ret = "Invalid vehicle blueprint or condition.";
    }
    else if (!ret)
    {
        ret = catch(vehicle->set("current structure",
            record["current structure"]); nolog);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping restoreVehicleRecord(mixed vehicleRecord,
    mapping restoredVehicleIds)
{
    mapping ret = ([ "failure": "" ]);
    mapping record = mappingp(vehicleRecord) ? vehicleRecord : ([]);
    string vehicleId = record["id"];
    object vehicle = 0;
    mixed errors = 0;

    if (stringp(vehicleId) && mappingp(record) &&
        stringp(record["item data"]) &&
        intp(record["current structure"]) &&
        record["current structure"] >= 0 &&
        !member(restoredVehicleIds, vehicleId))
    {
        errors = catch(vehicle =
            clone_object("/lib/items/vehicle.c"); nolog);
        if (!errors && objectp(vehicle))
        {
            errors = configureRestoredVehicle(vehicle, record);
        }
    }
    else
    {
        errors = "Invalid or duplicate saved vehicle record.";
    }
    if (errors)
    {
        ret["failure"] = sprintf("Could not restore vehicle %O: %O",
            vehicleId, errors);
        if (objectp(vehicle))
        {
            destruct(vehicle);
        }
    }
    else if (objectp(vehicle))
    {
        ret["vehicle"] = vehicle;
        ret["vehicle id"] = vehicleId;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping restoreVehicles(mixed *savedVehicles)
{
    mapping ret = ([
        "vehicles": ({}),
        "vehicle ids": ([]),
        "failure": ""
    ]);
    object *restoredVehicles = ret["vehicles"];
    mapping restoredVehicleIds = ret["vehicle ids"];

    foreach (mixed vehicleRecord in savedVehicles)
    {
        if (!sizeof(ret["failure"]))
        {
            mapping result = restoreVehicleRecord(vehicleRecord,
                restoredVehicleIds);
            if (sizeof(result["failure"]))
            {
                ret["failure"] = result["failure"];
            }
            else if (objectp(result["vehicle"]))
            {
                restoredVehicles += ({ result["vehicle"] });
                restoredVehicleIds[result["vehicle id"]] =
                    result["vehicle"];
            }
        }
    }
    ret["vehicles"] = restoredVehicles;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping restoreTradeRuns(mapping savedTradeRuns,
    mapping restoredVehicleIds)
{
    mapping ret = ([ "trade runs": ([]), "failure": "" ]);
    foreach (string runId in m_indices(savedTradeRuns))
    {
        mixed vehicleId = savedTradeRuns[runId];
        if (stringp(runId) && stringp(vehicleId) &&
            objectp(restoredVehicleIds[vehicleId]))
        {
            ret["trade runs"][runId] = restoredVehicleIds[vehicleId];
        }
        else
        {
            ret["failure"] = sprintf(
                "Invalid saved trade-run assignment for %s.", runId);
            break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void destroyRestoredTraderVehicles(
    object *restoredVehicles)
{
    foreach (object vehicle in restoredVehicles)
    {
        if (objectp(vehicle))
        {
            destruct(vehicle);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping prepareRestore(object user, mapping snapshot)
{
    mapping ret = ([
        "vehicles": ({}),
        "trade runs": ([]),
        "failure": ""
    ]);
    mapping company = snapshot["company"];
    int recordVersion = to_int(snapshot["record version"]);
    ret["failure"] = validateSnapshot(snapshot, recordVersion);
    mapping vehicleResult = ([ "vehicle ids": ([]) ]);

    if (!sizeof(ret["failure"]))
    {
        vehicleResult = restoreVehicles(snapshot["vehicles"]);
        ret["failure"] = vehicleResult["failure"];
        ret["vehicles"] = vehicleResult["vehicles"];
    }
    if (!sizeof(ret["failure"]))
    {
        mapping reconciliation =
            getService("vehicleManagement")->reconcileVehicleCrew(
                user, ret["vehicles"]);
        if (!mappingp(reconciliation) || !reconciliation["success"])
        {
            ret["failure"] = sprintf("Could not reconcile restored "
                "vehicle crew: %O", mappingp(reconciliation) ?
                reconciliation["issues"] : 0);
        }
    }
    if (!sizeof(ret["failure"]) &&
        !getService("travel")->validJourney(
            mappingp(company["journey"]) ? company["journey"] : ([]),
            vehicleResult["vehicle ids"]))
    {
        ret["failure"] = "Invalid saved trading journey.";
    }
    if (!sizeof(ret["failure"]) &&
        !getService("holdingFleetDispatch")->
            validHoldingFleetDispatches(
                mappingp(company["holding fleet dispatches"]) ?
                    company["holding fleet dispatches"] : ([]),
                ret["vehicles"]))
    {
        ret["failure"] = "Invalid saved holding fleet dispatch.";
    }
    if (!sizeof(ret["failure"]))
    {
        mapping runs = restoreTradeRuns(
            mappingp(snapshot["trade runs"]) ? snapshot["trade runs"] :
                ([]),
            vehicleResult["vehicle ids"]);
        ret["failure"] = runs["failure"];
        ret["trade runs"] = runs["trade runs"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping normalizedCompany(mapping company)
{
    mapping ret = copyTraderPersistenceValue(company);
    if (!mappingp(ret["hull projects"]))
    {
        ret["hull projects"] = ([]);
    }
    if (!mappingp(ret["journey"]))
    {
        ret["journey"] = ([]);
    }
    if (!mappingp(ret["travel encounter cooldowns"]))
    {
        ret["travel encounter cooldowns"] = ([]);
    }
    if (!mappingp(ret["personal warehouse transfer receipts"]))
    {
        ret["personal warehouse transfer receipts"] = ([]);
    }
    if (!pointerp(ret["personal warehouse transfer receipt order"]))
    {
        ret["personal warehouse transfer receipt order"] = ({});
    }
    if (!mappingp(ret["pending personal warehouse transfer"]))
    {
        ret["pending personal warehouse transfer"] = ([]);
    }
    if (!mappingp(ret["bank transaction receipts"]))
    {
        ret["bank transaction receipts"] = ([]);
    }
    if (!pointerp(ret["bank transaction receipt order"]))
    {
        ret["bank transaction receipt order"] = ({});
    }
    if (!mappingp(ret["pending bank transaction"]))
    {
        ret["pending bank transaction"] = ([]);
    }
    if (!mappingp(ret["holding fleet dispatches"]))
    {
        ret["holding fleet dispatches"] = ([]);
    }
    if (!mappingp(ret["recurring local market orders"]))
    {
        ret["recurring local market orders"] = ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void commitRestore(object user, mapping snapshot,
    mapping restore, int recordVersion)
{
    object environmentService = getService("environment");
    int lastCalculationYear = recordVersion == 2 ?
        snapshot["last interest calculation year"] :
        environmentService->currentYear();
    int lastCalculationDay = snapshot["last interest calculation"];

    if (recordVersion == 1 &&
        lastCalculationDay > environmentService->currentDay() &&
        lastCalculationYear > 0)
    {
        lastCalculationYear--;
    }
    user->setTraderStateFromPersistence(
        normalizedCompany(snapshot["company"]), snapshot["location"],
        snapshot["experience"], lastCalculationDay,
        lastCalculationYear, restore["vehicles"], restore["trade runs"]);
    getService("vehicleHull")->reconcileHullConstructionProjects(user);
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreSnapshot(object user, mapping snapshot)
{
    mapping restore = prepareRestore(user, snapshot);

    if (sizeof(restore["failure"]))
    {
        destroyRestoredTraderVehicles(restore["vehicles"]);
        raise_error(sprintf("%s\n", restore["failure"]));
    }
    else
    {
        commitRestore(user, snapshot, restore,
            to_int(snapshot["record version"]));
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void loadTrader(object user, mapping data,
    object persistence)
{
    if (objectp(user) && isValidPersistenceObject(persistence))
    {
        user->clearTraderStateForPersistence();
        mapping snapshot = mappingp(data["trader"]) ?
            data["trader"] : ([]);

        if (sizeof(snapshot))
        {
            restoreSnapshot(user, snapshot);
        }
    }
}
