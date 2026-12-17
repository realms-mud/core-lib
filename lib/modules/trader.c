//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/core/thing.c";

public nomask int persistTravelEncounterSnapshot();

private mapping tradingCompany = ([]);
private string currentLocation = "";
private int tradingExperience = 0;
private int lastInterestCalculation = 0;
private int lastInterestCalculationYear = 0;

private object *vehicles = ({});
private mapping tradeRunVehicles = ([]);

/////////////////////////////////////////////////////////////////////////////
private void initializeFactions()
{
    object factionDict = getService("factions");
    if (factionDict)
    {
        string *factionPaths = factionDict->getTradingFactions();
        object factionService = getModule("factions");
        if (factionService && sizeof(factionPaths))
        {
            foreach (string factionPath in factionPaths)
            {
                if (file_size(factionPath) > 0)
                {
                    factionService->updateFactionDisposition(factionPath, 0);
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private mapping defaultTradingCompany()
{
    return ([
        "firm name": "",
        "cash": 0,
        "bank": 0,
        "debt": 0,
        "starting choice": 0,
        "next vehicle id": 1,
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
private mixed copyTraderValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyTraderValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyTraderValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void clearTraderState()
{
    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle))
        {
            destruct(vehicle);
        }
    }
    tradingCompany = ([]);
    currentLocation = "";
    tradingExperience = 0;
    lastInterestCalculation = 0;
    lastInterestCalculationYear = 0;
    vehicles = ({});
    tradeRunVehicles = ([]);
}

/////////////////////////////////////////////////////////////////////////////
public void initializeTrader()
{
    if (!sizeof(tradingCompany))
    {
        tradingCompany = defaultTradingCompany();
        vehicles = ({});
        tradeRunVehicles = ([]);
        currentLocation = "";
        tradingExperience = 0;
        object envDict = getService("environment");
        lastInterestCalculation = envDict->currentDay();
        lastInterestCalculationYear = envDict->currentYear();
        initializeFactions();
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getHullConstructionProject(string requestId)
{
    mapping ret = ([]);
    if (stringp(requestId) &&
        mappingp(tradingCompany["hull projects"]) &&
        member(tradingCompany["hull projects"], requestId))
    {
        ret = copyTraderValue(
            tradingCompany["hull projects"][requestId]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getHullConstructionProjects(string location)
{
    mapping ret = ([]);
    if (mappingp(tradingCompany["hull projects"]))
    {
        foreach (string requestId, mapping project
            in tradingCompany["hull projects"])
        {
            if (mappingp(project) &&
                (!stringp(location) || !sizeof(location) ||
                    project["location"] == location))
            {
                ret[requestId] = copyTraderValue(project);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int updateHullConstructionProject(string requestId,
    mapping project)
{
    int ret = 0;
    if (stringp(requestId) && sizeof(requestId))
    {
        if (mappingp(project) && sizeof(project))
        {
            if (!mappingp(tradingCompany["hull projects"]))
            {
                tradingCompany["hull projects"] = ([]);
            }
            tradingCompany["hull projects"][requestId] =
                copyTraderValue(project);
        }
        else if (mappingp(tradingCompany["hull projects"]))
        {
            m_delete(tradingCompany["hull projects"], requestId);
        }
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int updateHullConstructionMaterials(string location,
    mapping plan, int consume)
{
    int ret = 0;
    if (stringp(location) && mappingp(plan) &&
        mappingp(tradingCompany["warehouses"][location]) &&
        mappingp(tradingCompany["warehouses"][location]["inventory"]))
    {
        mapping warehouse = tradingCompany["warehouses"][location];
        foreach (string item, int quantity in plan)
        {
            if (consume)
            {
                warehouse["inventory"][item] -= quantity;
                if (warehouse["inventory"][item] <= 0)
                {
                    m_delete(warehouse["inventory"], item);
                }
            }
            else
            {
                if (!member(warehouse["inventory"], item))
                {
                    warehouse["inventory"][item] = 0;
                }
                warehouse["inventory"][item] += quantity;
            }
        }
        tradingCompany["warehouses"][location] = warehouse;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int makeHullConstructionProjectDueForTesting(
    string requestId)
{
    int ret = 0;
    if (mappingp(tradingCompany["hull projects"]) &&
        member(tradingCompany["hull projects"], requestId) &&
        tradingCompany["hull projects"][requestId]["status"] ==
            "in progress")
    {
        tradingCompany["hull projects"][requestId]
            ["construction completion"] = time() - 1;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public object *getVehicles()
{
    vehicles = filter(vehicles, (: objectp($1) :));
    object *result = vehicles + ({});
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTraderStateForPersistence()
{
    return ([
        "company": tradingCompany,
        "location": currentLocation,
        "experience": tradingExperience,
        "last interest calculation": lastInterestCalculation,
        "last interest calculation year": lastInterestCalculationYear,
        "vehicles": getVehicles(),
        "trade runs": tradeRunVehicles
    ]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void clearTraderStateForPersistence()
{
    clearTraderState();
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setTraderStateFromPersistence(mapping company,
    string location, int experience, int interestDay, int interestYear,
    object *restoredVehicles, mapping restoredTradeRuns)
{
    tradingCompany = company;
    currentLocation = location;
    tradingExperience = experience;
    lastInterestCalculation = interestDay;
    lastInterestCalculationYear = interestYear;
    vehicles = restoredVehicles;
    tradeRunVehicles = restoredTradeRuns;
}

/////////////////////////////////////////////////////////////////////////////
static nomask mapping sendTrader()
{
    return getService("traderPersistence")->serializeTrader(this_object());
}

/////////////////////////////////////////////////////////////////////////////
static nomask void loadTrader(mapping data, object persistence)
{
    getService("traderPersistence")->loadTrader(this_object(), data,
        persistence);
}

/////////////////////////////////////////////////////////////////////////////
public int hasStartingChoice()
{
    return tradingCompany["starting choice"] != 0;
}

/////////////////////////////////////////////////////////////////////////////
public int getStartingChoice()
{
    return tradingCompany["starting choice"];
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasTraderWarehouses()
{
    return mappingp(tradingCompany["warehouses"]) &&
        sizeof(tradingCompany["warehouses"]) > 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setStartingChoice(int choice)
{
    int ret = 0;
    if (intp(choice))
    {
        tradingCompany["starting choice"] = choice;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int fleetVehicleIdInUse(string id, object excludedVehicle)
{
    int ret = 0;
    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle) && vehicle != excludedVehicle &&
            vehicle->query("fleet id") == id)
        {
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string assignFleetVehicleId(object vehicle)
{
    string ret = objectp(vehicle) ? vehicle->query("fleet id") : 0;
    if (objectp(vehicle) &&
        (!stringp(ret) || !sizeof(ret) ||
            fleetVehicleIdInUse(ret, vehicle)))
    {
        int nextId = mappingp(tradingCompany) &&
            intp(tradingCompany["next vehicle id"]) ?
            tradingCompany["next vehicle id"] : 1;
        ret = sprintf("fleet-%d", nextId);
        while (fleetVehicleIdInUse(ret, vehicle))
        {
            nextId++;
            ret = sprintf("fleet-%d", nextId);
        }
        tradingCompany["next vehicle id"] = nextId + 1;
        vehicle->set("fleet id", ret);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int addTraderVehicleState(object vehicle)
{
    int ret = 0;
    if (objectp(vehicle) && member(vehicles, vehicle) == -1)
    {
        assignFleetVehicleId(vehicle);
        vehicles += ({ vehicle });
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public object addVehicle(string type, string location)
{
    object vehicle = 0;
    if (type && stringp(type) && location && stringp(location))
    {
        vehicle = clone_object("/lib/items/vehicle.c");
        vehicle->set("vehicle type", type);
        vehicle->setLocation(location);

        vehicle->set("name", sprintf("%s #%d", capitalize(type), 
            sizeof(filter(vehicles, 
            (: objectp($1) && $1->query("vehicle type") == $2 :), type)) + 1));

        assignFleetVehicleId(vehicle);
        vehicles += ({ vehicle });
    }
    return vehicle;
}

/////////////////////////////////////////////////////////////////////////////
public object *getVehiclesAtLocation(string location)
{
    vehicles = filter(vehicles, (: objectp($1) :));
    return filter(vehicles, (: $1->getLocation() == $2 :), location);
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getTraderVehicleId(object vehicle)
{
    string ret = "";
    if (objectp(vehicle) && member(vehicles, vehicle) > -1)
    {
        ret = assignFleetVehicleId(vehicle);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getTraderVehicleById(string id)
{
    object ret = 0;
    int ambiguous = 0;
    if (stringp(id) && sizeof(id))
    {
        foreach (object vehicle in vehicles)
        {
            if (objectp(vehicle) && assignFleetVehicleId(vehicle) == id)
            {
                if (objectp(ret))
                {
                    ambiguous = 1;
                }
                else
                {
                    ret = vehicle;
                }
            }
        }
    }
    return ambiguous ? 0 : ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int vehicleLockedByHoldingDispatch(object vehicle)
{
    return objectp(vehicle) &&
        getService("holdingFleetDispatch")->
            isVehicleLockedForDispatch(this_object(), vehicle);
}

/////////////////////////////////////////////////////////////////////////////
public int removeVehicle(object vehicle)
{
    int ret = 0;
    mapping journey = mappingp(tradingCompany["journey"]) ?
        tradingCompany["journey"] : ([]);
    int journeyPending = getService("travel")->activeJourney(journey);

    if (objectp(vehicle) && (member(vehicles, vehicle) > -1) &&
        !journeyPending && !vehicleLockedByHoldingDispatch(vehicle))
    {
        // Unassign from any trade runs
        foreach (string key in m_indices(tradeRunVehicles))
        {
            if (tradeRunVehicles[key] == vehicle)
            {
                m_delete(tradeRunVehicles, key);
            }
        }
        vehicles -= ({ vehicle });
        destruct(vehicle);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int assignVehicleToTradeRun(string tradeRunId, object vehicle)
{
    int ret = 0;
    if (objectp(vehicle) &&
        !getService("travel")->isVehicleOnPendingJourney(this_object(),
            vehicle) && !vehicleLockedByHoldingDispatch(vehicle))
    {
        int alreadyAssigned = 0;
        foreach (string key in m_indices(tradeRunVehicles))
        {
            if (tradeRunVehicles[key] == vehicle)
            {
                alreadyAssigned = 1;
                break;
            }
        }
        if (!alreadyAssigned)
        {
            tradeRunVehicles[tradeRunId] = vehicle;
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void unassignVehicleFromTradeRun(string tradeRunId)
{
    if (member(tradeRunVehicles, tradeRunId))
    {
        m_delete(tradeRunVehicles, tradeRunId);
    }
}

/////////////////////////////////////////////////////////////////////////////
public object getVehicleForTradeRun(string tradeRunId)
{
    object result = 0;
    if (member(tradeRunVehicles, tradeRunId))
    {
        result = tradeRunVehicles[tradeRunId];
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setTradingFirmName(string name)
{
    int ret = 0;
    if (stringp(name))
    {
        tradingCompany["firm name"] = name;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public string getFirmName()
{
    string result = "Unnamed Trading Company";
    if (tradingCompany["firm name"] != "")
    {
        result = tradingCompany["firm name"];
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasTradingFirmName()
{
    return stringp(tradingCompany["firm name"]) &&
        sizeof(tradingCompany["firm name"]) > 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTradingFinancialState()
{
    return ([
        "cash": tradingCompany["cash"],
        "bank": tradingCompany["bank"],
        "debt": tradingCompany["debt"],
        "last interest calculation": lastInterestCalculation,
        "last interest calculation year": lastInterestCalculationYear
    ]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasTradingFinancialState()
{
    return sizeof(tradingCompany) > 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setTradingFinancialState(mapping state)
{
    int ret = 0;
    if (mappingp(state) && intp(state["cash"]) &&
        intp(state["bank"]) && intp(state["debt"]) &&
        intp(state["last interest calculation"]) &&
        intp(state["last interest calculation year"]))
    {
        tradingCompany["cash"] = state["cash"];
        tradingCompany["bank"] = state["bank"];
        tradingCompany["debt"] = state["debt"];
        lastInterestCalculation = state["last interest calculation"];
        lastInterestCalculationYear =
            state["last interest calculation year"];
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int getCash()
{
    int result = tradingCompany["cash"];
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int addCash(int amount)
{
    int ret = 0;
    if (intp(amount))
    {
        tradingCompany["cash"] += amount;
        if (tradingCompany["cash"] < 0)
        {
            tradingCompany["cash"] = 0;
        }
        ret = tradingCompany["cash"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int getBank()
{
    int result = tradingCompany["bank"];
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int getDebt()
{
    int result = tradingCompany["debt"];
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int getVehicleCapacityForTradeRun(string tradeRunId)
{
    int result = 0;
    object vehicle = getVehicleForTradeRun(tradeRunId);
    if (objectp(vehicle))
    {
        result = vehicle->getCapacity();
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int getVehicleUsedSpaceForTradeRun(string tradeRunId)
{
    int result = 0;
    object vehicle = getVehicleForTradeRun(tradeRunId);
    if (objectp(vehicle))
    {
        result = vehicle->getUsedSpace();
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int getVehicleFreeSpaceForTradeRun(string tradeRunId)
{
    int result = 0;
    object vehicle = getVehicleForTradeRun(tradeRunId);
    if (objectp(vehicle))
    {
        result = vehicle->getFreeSpace();
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int addCargoToVehicleForTradeRun(string tradeRunId, string item, int quantity)
{
    int ret = 0;
    object vehicle = getVehicleForTradeRun(tradeRunId);
    if (objectp(vehicle) &&
        !getService("travel")->isVehicleOnPendingJourney(this_object(),
            vehicle) && !vehicleLockedByHoldingDispatch(vehicle))
    {
        ret = vehicle->addCargo(item, quantity);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int removeCargoFromVehicleForTradeRun(string tradeRunId, string item, int quantity)
{
    int ret = 0;
    object vehicle = getVehicleForTradeRun(tradeRunId);
    if (objectp(vehicle) &&
        !getService("travel")->isVehicleOnPendingJourney(this_object(),
            vehicle) && !vehicleLockedByHoldingDispatch(vehicle))
    {
        ret = vehicle->removeCargo(item, quantity);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int getCargoQuantityForTradeRun(string tradeRunId, string item)
{
    int result = 0;
    object vehicle = getVehicleForTradeRun(tradeRunId);
    if (objectp(vehicle))
    {
        result = vehicle->getCargoQuantity(item);
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getVehicleBlueprintForTradeRun(string tradeRunId)
{
    mapping result = ([]);
    object vehicle = getVehicleForTradeRun(tradeRunId);
    if (objectp(vehicle))
    {
        result = vehicle->getBlueprint();
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getWarehouseState(string location)
{
    mapping ret = ([]);
    if (stringp(location) && mappingp(tradingCompany["warehouses"]) &&
        member(tradingCompany["warehouses"], location))
    {
        ret = copyTraderValue(tradingCompany["warehouses"][location]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getRecurringLocalMarketOrders()
{
    mapping ret = ([]);
    if (mappingp(tradingCompany["recurring local market orders"]))
    {
        ret = copyTraderValue(
            tradingCompany["recurring local market orders"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setRecurringLocalMarketOrder(string orderId,
    mapping order)
{
    int ret = 0;
    mapping existingOrders =
        tradingCompany["recurring local market orders"];
    if (stringp(orderId) && sizeof(orderId) > 0 &&
        sizeof(orderId) <= 80 && mappingp(order) &&
        stringp(order["port"]) && sizeof(order["port"]) > 0 &&
        sizeof(order["port"]) <= 128 &&
        stringp(order["commodity"]) &&
        sizeof(order["commodity"]) > 0 &&
        sizeof(order["commodity"]) <= 256 &&
        member(({ "buy", "sell" }), order["action"]) >= 0 &&
        intp(order["quantity"]) && order["quantity"] > 0 &&
        order["quantity"] <= 100 && intp(order["cadence"]) &&
        order["cadence"] >= 60 && order["cadence"] <= 604800 &&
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
                sizeof(order["last operation id"]) <= 512)) &&
        (!mappingp(existingOrders) || member(existingOrders, orderId) ||
            sizeof(existingOrders) < 16))
    {
        if (!mappingp(tradingCompany["recurring local market orders"]))
        {
            tradingCompany["recurring local market orders"] = ([]);
        }
        tradingCompany["recurring local market orders"][orderId] =
            copyTraderValue(order);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int removeRecurringLocalMarketOrder(string orderId)
{
    int ret = 0;
    mapping orders = tradingCompany["recurring local market orders"];
    if (stringp(orderId) && mappingp(orders) &&
        member(orders, orderId))
    {
        m_delete(orders, orderId);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setWarehouseState(string location, mapping warehouse)
{
    int ret = 0;
    if (stringp(location) && mappingp(warehouse))
    {
        if (!mappingp(tradingCompany["warehouses"]))
        {
            tradingCompany["warehouses"] = ([]);
        }
        tradingCompany["warehouses"][location] = copyTraderValue(warehouse);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPersonalWarehouseTransferReceipt(string requestId)
{
    mapping ret = ([]);
    mapping receipts =
        tradingCompany["personal warehouse transfer receipts"];
    if (stringp(requestId) && mappingp(receipts) &&
        mappingp(receipts[requestId]))
    {
        ret = copyTraderValue(receipts[requestId]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int recordPersonalWarehouseTransferReceipt(string requestId,
    mapping receipt)
{
    int ret = 0;
    if (stringp(requestId) && sizeof(requestId) > 0 &&
        sizeof(requestId) <= 128 && mappingp(receipt) &&
        (receipt["direction"] == "deposit" ||
            receipt["direction"] == "withdraw") &&
        stringp(receipt["item"]) && sizeof(receipt["item"]) > 0 &&
        intp(receipt["quantity"]) && receipt["quantity"] > 0 &&
        stringp(receipt["location"]) && sizeof(receipt["location"]) > 0)
    {
        mapping receipts =
            tradingCompany["personal warehouse transfer receipts"];
        string *order =
            tradingCompany["personal warehouse transfer receipt order"];
        if (!mappingp(receipts))
        {
            receipts = ([]);
            tradingCompany["personal warehouse transfer receipts"] =
                receipts;
        }
        if (!pointerp(order))
        {
            order = ({});
        }
        if (!member(receipts, requestId))
        {
            receipts[requestId] = copyTraderValue(receipt);
            order += ({ requestId });
            while (sizeof(order) > 64)
            {
                m_delete(receipts, order[0]);
                order = order[1..];
            }
            tradingCompany["personal warehouse transfer receipt order"] =
                order;
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int removePersonalWarehouseTransferReceipt(string requestId)
{
    int ret = 0;
    mapping receipts =
        tradingCompany["personal warehouse transfer receipts"];
    string *order =
        tradingCompany["personal warehouse transfer receipt order"];
    if (stringp(requestId) && mappingp(receipts) &&
        member(receipts, requestId))
    {
        m_delete(receipts, requestId);
        if (pointerp(order))
        {
            string *updatedOrder = ({});
            foreach (string entry in order)
            {
                if (entry != requestId)
                {
                    updatedOrder += ({ entry });
                }
            }
            tradingCompany["personal warehouse transfer receipt order"] =
                updatedOrder;
        }
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPendingPersonalWarehouseTransfer()
{
    mapping ret = ([]);
    if (mappingp(tradingCompany["pending personal warehouse transfer"]))
    {
        ret = copyTraderValue(
            tradingCompany["pending personal warehouse transfer"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setPendingPersonalWarehouseTransfer(mapping transfer)
{
    int ret = 0;
    mapping existing =
        tradingCompany["pending personal warehouse transfer"];
    if (mappingp(transfer) &&
        stringp(transfer["request id"]) &&
        sizeof(transfer["request id"]) > 0 &&
        sizeof(transfer["request id"]) <= 128 &&
        (transfer["direction"] == "deposit" ||
            transfer["direction"] == "withdraw") &&
        stringp(transfer["item"]) && sizeof(transfer["item"]) > 0 &&
        intp(transfer["quantity"]) && transfer["quantity"] > 0 &&
        stringp(transfer["location"]) && sizeof(transfer["location"]) > 0)
    {
        if (!mappingp(existing) || !sizeof(existing))
        {
            tradingCompany["pending personal warehouse transfer"] =
                copyTraderValue(transfer);
            ret = 1;
        }
        else
        {
            ret = existing["request id"] == transfer["request id"] &&
                existing["direction"] == transfer["direction"] &&
                existing["item"] == transfer["item"] &&
                existing["quantity"] == transfer["quantity"] &&
                existing["location"] == transfer["location"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int clearPendingPersonalWarehouseTransfer(string requestId)
{
    int ret = 0;
    mapping pending =
        tradingCompany["pending personal warehouse transfer"];
    if (stringp(requestId) && mappingp(pending) &&
        pending["request id"] == requestId)
    {
        tradingCompany["pending personal warehouse transfer"] = ([]);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getBankTransactionReceipt(string requestId)
{
    mapping ret = ([]);
    mapping receipts = tradingCompany["bank transaction receipts"];
    if (stringp(requestId) && mappingp(receipts) &&
        mappingp(receipts[requestId]))
    {
        ret = copyTraderValue(receipts[requestId]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int recordBankTransactionReceipt(string requestId,
    mapping receipt)
{
    int ret = 0;
    if (stringp(requestId) && sizeof(requestId) > 0 &&
        sizeof(requestId) <= 128 && mappingp(receipt) &&
        member(({ "deposit", "withdraw", "borrow", "repay" }),
            receipt["type"]) >= 0 &&
        intp(receipt["amount"]) && receipt["amount"] > 0)
    {
        mapping receipts = tradingCompany["bank transaction receipts"];
        string *order =
            tradingCompany["bank transaction receipt order"];
        if (!mappingp(receipts))
        {
            receipts = ([]);
            tradingCompany["bank transaction receipts"] = receipts;
        }
        if (!pointerp(order))
        {
            order = ({});
        }
        if (!member(receipts, requestId))
        {
            receipts[requestId] = copyTraderValue(receipt);
            order += ({ requestId });
            while (sizeof(order) > 64)
            {
                m_delete(receipts, order[0]);
                order = order[1..];
            }
            tradingCompany["bank transaction receipt order"] = order;
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int removeBankTransactionReceipt(string requestId)
{
    int ret = 0;
    mapping receipts = tradingCompany["bank transaction receipts"];
    string *order = tradingCompany["bank transaction receipt order"];
    if (stringp(requestId) && mappingp(receipts) &&
        member(receipts, requestId))
    {
        m_delete(receipts, requestId);
        if (pointerp(order))
        {
            string *updatedOrder = ({});
            foreach (string entry in order)
            {
                if (entry != requestId)
                {
                    updatedOrder += ({ entry });
                }
            }
            tradingCompany["bank transaction receipt order"] = updatedOrder;
        }
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPendingBankTransaction()
{
    mapping ret = ([]);
    if (mappingp(tradingCompany["pending bank transaction"]))
    {
        ret = copyTraderValue(tradingCompany["pending bank transaction"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setPendingBankTransaction(mapping transaction)
{
    int ret = 0;
    mapping existing = tradingCompany["pending bank transaction"];
    if (mappingp(transaction) && stringp(transaction["request id"]) &&
        sizeof(transaction["request id"]) > 0 &&
        sizeof(transaction["request id"]) <= 128 &&
        member(({ "deposit", "withdraw", "borrow", "repay" }),
            transaction["type"]) >= 0 &&
        intp(transaction["amount"]) && transaction["amount"] > 0)
    {
        if (!mappingp(existing) || !sizeof(existing))
        {
            tradingCompany["pending bank transaction"] =
                copyTraderValue(transaction);
            ret = 1;
        }
        else
        {
            ret = existing["request id"] == transaction["request id"] &&
                existing["type"] == transaction["type"] &&
                existing["amount"] == transaction["amount"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int clearPendingBankTransaction(string requestId)
{
    int ret = 0;
    mapping pending = tradingCompany["pending bank transaction"];
    if (stringp(requestId) && mappingp(pending) &&
        pending["request id"] == requestId)
    {
        tradingCompany["pending bank transaction"] = ([]);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int ensureWarehouseState(string location)
{
    int ret = 0;
    if (stringp(location) && sizeof(location) &&
        mappingp(tradingCompany["warehouses"]) &&
        member(tradingCompany["warehouses"], location) &&
        mappingp(tradingCompany["warehouses"][location]))
    {
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int removeWarehouseState(string location)
{
    int ret = 0;
    if (stringp(location) && sizeof(location) &&
        mappingp(tradingCompany["warehouses"]) &&
        member(tradingCompany["warehouses"], location))
    {
        m_delete(tradingCompany["warehouses"], location);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getWarehouse(string location)
{
    mapping result = ([
        "capacity": 0,
        "inventory": ([]),
        "rent paid": 0
    ]);
    string useLocation = location;
    if (!useLocation)
    {
        useLocation = currentLocation;
    }
    if (mappingp(tradingCompany["warehouses"]) &&
        member(tradingCompany["warehouses"], useLocation))
    {
        result = copyTraderValue(
            tradingCompany["warehouses"][useLocation]);
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public string getCurrentLocation()
{
    string result = currentLocation;
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public void setCurrentLocation(string location)
{
    if (location && stringp(location) && sizeof(location) > 0)
    {
        currentLocation = location;
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTravelJourneyState()
{
    return mappingp(tradingCompany["journey"]) ?
        copyTraderValue(tradingCompany["journey"]) : ([]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setTravelJourneyState(mapping journey)
{
    int ret = 0;
    if (mappingp(journey))
    {
        tradingCompany["journey"] = copyTraderValue(journey);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getTravelEncounterCooldowns()
{
    return mappingp(tradingCompany["travel encounter cooldowns"]) ?
        copyTraderValue(tradingCompany["travel encounter cooldowns"]) :
        ([]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setTravelEncounterCooldowns(mapping cooldowns)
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
    if (ret)
    {
        tradingCompany["travel encounter cooldowns"] =
            copyTraderValue(cooldowns);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getTravelJourneyCash()
{
    return intp(tradingCompany["cash"]) ? tradingCompany["cash"] : 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setTravelJourneyCash(int cash)
{
    int ret = 0;
    if (intp(cash) && cash >= 0)
    {
        tradingCompany["cash"] = cash;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int getTradingExperience()
{
    int result = tradingExperience;
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public void setTradingExperience(int amount)
{
    if (intp(amount) && amount >= 0)
    {
        tradingExperience = amount;
    }
}

/////////////////////////////////////////////////////////////////////////////
public mapping getActiveContracts()
{
    mapping result = tradingCompany["active contracts"] + ([]);
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public int acceptContract(string contractId, mapping contractData)
{
    int ret = 0;
    if (contractId && mappingp(contractData))
    {
        tradingCompany["active contracts"][contractId] = contractData;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int removeActiveContract(string contractId)
{
    int ret = 0;
    if (member(tradingCompany["active contracts"], contractId))
    {
        m_delete(tradingCompany["active contracts"], contractId);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public int completeContract(string contractId)
{
    return removeActiveContract(contractId);
}

/////////////////////////////////////////////////////////////////////////////
public int setActiveContract(string contractId, mapping contractData)
{
    int ret = 0;
    if (contractId && mappingp(contractData) && 
        member(tradingCompany["active contracts"], contractId))
    {
        tradingCompany["active contracts"][contractId] = contractData;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected int saveTraderStateForPersistence()
{
    int ret = 1;
    if (interactive(this_object()))
    {
        mixed saveError = catch(this_object()->save(); nolog);
        ret = !saveError;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected int persistBankTransactionSnapshot()
{
    return this_object()->persistTraderBankSnapshot();
}

/////////////////////////////////////////////////////////////////////////////
public int persistBankTransactionState()
{
    return persistBankTransactionSnapshot();
}

/////////////////////////////////////////////////////////////////////////////
public nomask int persistTradingState()
{
    return saveTraderStateForPersistence();
}

/////////////////////////////////////////////////////////////////////////////
public nomask int persistTraderStateForService()
{
    return saveTraderStateForPersistence();
}

/////////////////////////////////////////////////////////////////////////////
public int persistTravelEncounterState()
{
    int ret = 0;

    if (program_name(previous_object()) ==
        "/lib/services/travelService.c")
    {
        ret = persistTravelEncounterSnapshot();
    }
    return ret;
}
