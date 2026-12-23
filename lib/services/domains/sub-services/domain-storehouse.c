//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask string storehouseItemBlueprint(object item)
{
    string ret = "";
    if (objectp(item))
    {
        ret = regreplace(object_name(item), "#.*$", "", 1) + ".c";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int storehouseOwner(object user, string location)
{
    int ret = objectp(user) &&
        function_exists("getPlayerHoldingLocations", user) &&
        function_exists("hasCompletedDomainStorageForService", user) &&
        function_exists("hasDomainStorehouseLedgerForService", user);

    if (ret)
    {
        ret = member(user->getPlayerHoldingLocations(), location) > -1 &&
            (user->hasCompletedDomainStorageForService(location) ||
                user->hasDomainStorehouseLedgerForService(location));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainStorehouseCapacity(string floorplan)
{
    return this_object()->getDomainStorageCapacity(floorplan);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isRegisteredDomainPort(string portName)
{
    int ret = 0;
    object tradingService = getService("trading");

    if (stringp(portName) && sizeof(portName) &&
        objectp(tradingService))
    {
        foreach (object port in tradingService->getAvailablePorts())
        {
            if (objectp(port) && port->isPort() &&
                port->getPortName() == portName &&
                stringp(port->getPortAnchor()) &&
                sizeof(port->getPortAnchor()))
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validStorehousePortConfiguration(object user,
    string location, string portName, object warehouseService)
{
    int ret = storehouseOwner(user, location) &&
        objectp(warehouseService) &&
        warehouseService->hasWarehouseAtLocation(user, portName) &&
        warehouseService->getWarehouseLeaseStatus(user,
            portName)["active"] &&
        isRegisteredDomainPort(portName);
    if (ret)
    {
        ret = user->hasCompletedDomainStorehouseForService(location);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainStorehouseUsedSpace(mapping inventory)
{
    int ret = 0;
    if (mappingp(inventory))
    {
        foreach (string item, mixed quantity in inventory)
        {
            if (intp(quantity) && quantity > 0)
            {
                ret += quantity;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping storehouseState(object user, string location)
{
    mapping ret = ([]);
    if (storehouseOwner(user, location))
    {
        string floorplan =
            user->getDomainStorageFloorplanForService(location);
        int active = stringp(floorplan);
        mapping stored = user->getDomainStorehouseForService(location);
        ret = mappingp(stored) ? stored + ([]) : ([]);
        ret["active"] = active;
        ret["capacity"] = active ?
            domainStorehouseCapacity(floorplan) : 0;
        ret["floorplan"] = floorplan;
        ret["inventory"] = mappingp(stored["inventory"]) ?
            stored["inventory"] : ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getDomainStorehouseClerkForPlayer(object player,
    string location)
{
    object ret = 0;
    mapping state = storehouseState(player, location);
    mapping staff = objectp(player) ?
        player->getHenchmen("all", location) : 0;

    if (state["active"] && mappingp(staff))
    {
        foreach (string rosterId, object worker in staff)
        {
            mapping assignment = objectp(worker) ?
                worker->dutyAssignment() : 0;
            if (objectp(worker) && mappingp(assignment) &&
                assignment["duty"] == "domain storehouse clerk" &&
                assignment["reference"] == location &&
                !worker->isHirelingExpired())
            {
                ret = worker;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int assignDomainStorehouseClerkForPlayer(object player,
    string location, string rosterId)
{
    mapping state = storehouseState(player, location);
    mapping staff = objectp(player) ?
        player->getHenchmen("all", location) : 0;
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;
    mapping assignment = objectp(worker) ? worker->dutyAssignment() : 0;
    object currentClerk =
        getDomainStorehouseClerkForPlayer(player, location);
    int eligible = state["active"] && objectp(worker) &&
        mappingp(staff) && member(staff, rosterId) &&
        staff[rosterId] == worker && worker->activity() == "idle" &&
        !worker->isHirelingExpired();
    int ret = 0;

    if (eligible && mappingp(assignment) &&
        assignment["duty"] == "domain storehouse clerk" &&
        assignment["reference"] == location)
    {
        ret = 1;
    }
    else if (eligible && !mappingp(assignment) && !objectp(currentClerk) &&
        getService("domain")->assignHenchmanToDutyForPlayer(player, rosterId,
            "domain storehouse clerk", location))
    {
        if (player->persistDomainStockStateForService())
        {
            ret = 1;
        }
        else
        {
            if (!worker->releaseDuty("domain storehouse clerk", location))
            {
                raise_error("Could not roll back storehouse clerk "
                    "assignment.\n");
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseDomainStorehouseClerkForPlayer(object player,
    string location, string rosterId)
{
    mapping staff = objectp(player) ?
        player->getHenchmen("all", location) : 0;
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;
    mapping assignment = objectp(worker) ? worker->dutyAssignment() : 0;
    int valid = objectp(worker) && mappingp(staff) &&
        member(staff, rosterId) && staff[rosterId] == worker &&
        mappingp(assignment) &&
        assignment["duty"] == "domain storehouse clerk" &&
        assignment["reference"] == location;
    int ret = 0;

    if (valid && worker->releaseDuty("domain storehouse clerk", location))
    {
        if (player->persistDomainStockStateForService())
        {
            ret = 1;
        }
        else
        {
            if (!worker->assignDuty("domain storehouse clerk", location))
            {
                raise_error("Could not roll back storehouse clerk release.\n");
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validStorehouseDepositMaterial(object user,
    mapping state, string blueprint)
{
    int ret = objectp(user) && mappingp(state) && state["active"] &&
        getService("warehouse")->isRegisteredWarehouseCommodity(user,
            blueprint);
    if (ret && state["floorplan"] == "lumber yard")
    {
        ret = strstr(blueprint,
            "/lib/instances/items/materials/wood/") == 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int setStorehouseInventory(object user, string location,
    mapping storehouse)
{
    int ret = 0;
    if (objectp(user) && mappingp(storehouse) &&
        function_exists("setDomainStorehouseInventoryForService", user))
    {
        ret = user->setDomainStorehouseInventoryForService(location,
            storehouse);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int canonicalStorehouseOperationId(string operationId)
{
    int ret = stringp(operationId) && sizeof(operationId) <= 64 &&
        sizeof(regexp(({ operationId }),
            "^domain-storehouse-[0-9]+-[0-9]+$"));
    int timestamp;
    int nonce;
    if (ret)
    {
        ret = sscanf(operationId, "domain-storehouse-%d-%d",
            timestamp, nonce) == 2 &&
            operationId == sprintf("domain-storehouse-%d-%d",
                timestamp, nonce);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping storehouseRecord(mapping state)
{
    mapping ret = mappingp(state) ? state + ([]) : ([]);
    m_delete(ret, "capacity");
    m_delete(ret, "active");
    m_delete(ret, "floorplan");
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping storehouseOperation(string operationId,
    string direction, string blueprint, int quantity, string location,
    string portName, string vehicleId)
{
    mapping ret = ([
        "operation id": operationId,
        "direction": direction,
        "item": blueprint,
        "quantity": quantity,
        "location": location
    ]);
    if (stringp(portName) && sizeof(portName))
    {
        ret["port"] = portName;
    }
    if (stringp(vehicleId) && sizeof(vehicleId))
    {
        ret["vehicle id"] = vehicleId;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int storehouseReceiptStatus(mapping state,
    string operationId, string direction, string blueprint, mixed quantity,
    string location, string portName, string vehicleId)
{
    int ret = 0;
    mapping receipts = mappingp(state["transfer receipts"]) ?
        state["transfer receipts"] : ([]);
    mapping receipt = receipts[operationId];
    if (mappingp(receipt))
    {
        ret = intp(quantity) &&
            receipt["direction"] == direction &&
            receipt["item"] == blueprint &&
            receipt["quantity"] == quantity &&
            receipt["location"] == location &&
            (direction != "port transfer" ||
                receipt["port"] == portName) &&
            (direction != "vehicle transfer" ||
                receipt["vehicle id"] == vehicleId) ? 1 : -1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerStorehouseOperationStatus(object user,
    mapping state, string operationId, string direction, string blueprint,
    mixed quantity, string location, string portName, string vehicleId)
{
    int ret;
    mapping otherStorehouse;
    int operationStatus;
    ret = storehouseReceiptStatus(state, operationId, direction, blueprint,
        quantity, location, portName, vehicleId);
    if (!ret && objectp(user) &&
        function_exists("getPlayerHoldingLocations", user))
    {
        foreach (string holding in user->getPlayerHoldingLocations())
        {
            if (holding != location)
            {
                otherStorehouse =
                    user->getDomainStorehouseForService(holding);
                operationStatus = storehouseReceiptStatus(otherStorehouse,
                    operationId, direction, blueprint, quantity, location,
                    portName, vehicleId);
                if (operationStatus)
                {
                    ret = -1;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void recordStorehouseOperation(mapping state,
    string operationId, string direction, string blueprint, int quantity,
    string location, string portName, string vehicleId)
{
    mapping receipts = mappingp(state["transfer receipts"]) ?
        state["transfer receipts"] + ([]) : ([]);
    string *order = pointerp(state["transfer receipt order"]) ?
        state["transfer receipt order"] + ({}) : ({});
    mapping operation = storehouseOperation(operationId, direction,
        blueprint, quantity, location, portName, vehicleId);

    receipts[operationId] = operation + (["status": "committed"]);
    order += ({ operationId });
    while (sizeof(order) > 64)
    {
        m_delete(receipts, order[0]);
        order = order[1..];
    }
    state["transfer receipts"] = receipts;
    state["transfer receipt order"] = order;
    state["transfer intent"] = operation;
    state["pending selector action"] = operation;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping selectPersonalStorehouseItems(object user,
    string blueprint, int quantity)
{
    mapping ret = ([
        "items": ({}),
        "consumed": ([]),
        "original": ([]),
        "remaining": quantity
    ]);

    object warehouseService = getService("warehouse");
    foreach (object item in all_inventory(user))
    {
        if (ret["remaining"] > 0 &&
            warehouseService->isEligiblePersonalWarehouseItem(user, item) &&
            storehouseItemBlueprint(item) == blueprint)
        {
            int stack = item->query("quantity");
            if (intp(stack) && stack > 0)
            {
                int used = stack < ret["remaining"] ?
                    stack : ret["remaining"];
                ret["items"] += ({ item });
                ret["consumed"][item] = used;
                ret["original"][item] = stack;
                ret["remaining"] -= used;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int updateStorehouseDepositStacks(mapping transfer)
{
    int ret = 1;
    foreach (object item in transfer["items"])
    {
        if (transfer["consumed"][item] < transfer["original"][item])
        {
            int remaining = transfer["original"][item] -
                transfer["consumed"][item];
            ret &&= item->set("quantity", remaining) &&
                item->query("quantity") == remaining;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreStorehouseDepositStacks(mapping transfer)
{
    foreach (object item in transfer["items"])
    {
        if (objectp(item) &&
            transfer["consumed"][item] < transfer["original"][item])
        {
            item->set("quantity", transfer["original"][item]);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask object *removedStorehouseDepositStacks(mapping transfer)
{
    object *ret = ({});
    foreach (object item in transfer["items"])
    {
        if (transfer["consumed"][item] == transfer["original"][item])
        {
            ret += ({ item });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void destroyStorehouseDepositStacks(mapping transfer)
{
    foreach (object item in transfer["items"])
    {
        if (transfer["consumed"][item] == transfer["original"][item])
        {
            destruct(item);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int rollbackStorehousePortTransfer(object user,
    string location, mapping storehouse, string portName,
    mapping warehouse)
{
    int storehouseRestored = setStorehouseInventory(user, location,
        storehouse);
    int warehouseRestored = objectp(user) &&
        function_exists("setWarehouseState", user) &&
        user->setWarehouseState(portName, warehouse);

    if (!storehouseRestored || !warehouseRestored)
    {
        raise_error("Could not roll back an unsaved domain storehouse "
            "port transfer.\n");
    }
    return storehouseRestored && warehouseRestored;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int cargoMappingsMatch(mapping expected, mapping actual)
{
    int ret = mappingp(expected) && mappingp(actual) &&
        sizeof(expected) == sizeof(actual);
    if (ret)
    {
        foreach (mixed item, mixed quantity in expected)
        {
            if (!member(actual, item) || actual[item] != quantity)
            {
                ret = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int rollbackStorehouseVehicleTransfer(object user,
    string location, mapping storehouse, object vehicle, mapping cargo)
{
    int storehouseRestored = setStorehouseInventory(user, location,
        storehouse);
    int cargoRestored = objectp(vehicle);
    if (cargoRestored)
    {
        vehicle->set("cargo", cargo);
        cargoRestored = cargoMappingsMatch(cargo, vehicle->getCargo());
    }
    if (!storehouseRestored || !cargoRestored)
    {
        raise_error("Could not roll back an unsaved domain storehouse "
            "vehicle transfer.\n");
    }
    return storehouseRestored && cargoRestored;
}

/////////////////////////////////////////////////////////////////////////////
private nomask object holdingStorehouseVehicle(object user, string location,
    string vehicleId)
{
    object ret = 0;
    if (objectp(user) && stringp(vehicleId) && sizeof(vehicleId) &&
        function_exists("getTraderVehicleById", user))
    {
        object vehicle = user->getTraderVehicleById(vehicleId);
        object *vehicles = user->getVehiclesAtLocation(location);
        if (objectp(vehicle) && vehicle->getLocation() == location &&
            member(vehicles, vehicle) > -1 &&
            getService("vehicleManagement")->isVehicleTypeAllowedAtLocation(
                user, vehicle->query("vehicle type"), location) &&
            getService("vehicle")->vehicleIsTradeCapable(vehicle) &&
            !getService("travel")->isVehicleOnPendingJourney(user, vehicle) &&
            !getService("holdingFleetDispatch")->
                isVehicleLockedForDispatch(user, vehicle))
        {
            ret = vehicle;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistStorehouseTransfer(object user,
    object *removedItems)
{
    int ret = 0;
    if (objectp(user) && function_exists("persistPlayerState", user))
    {
        mixed failure = catch(ret = user->persistPlayerState(removedItems);
            nolog);
        if (failure)
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int rollbackStorehouseTransfer(object user, string location,
    mapping storehouse, mapping transfer)
{
    int ret = setStorehouseInventory(user, location, storehouse);
    if (ret && mappingp(transfer))
    {
        restoreStorehouseDepositStacks(transfer);
    }
    if (!ret)
    {
        raise_error("Could not roll back an unsaved domain storehouse "
            "transfer.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int domainStorehouseTransferNeedsReconnect(object user)
{
    int ret = 0;
    if (objectp(user) &&
        function_exists("domainStorehouseTransferNeedsReconnect", user))
    {
        ret = user->domainStorehouseTransferNeedsReconnect();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int configureDomainStorehousePortForPlayer(object user,
    string location, string portName)
{
    int ret = 0;
    object warehouseService = getService("warehouse");
    mapping state = storehouseState(user, location);

    if (validStorehousePortConfiguration(user, location, portName,
        warehouseService) && mappingp(state) && state["active"] &&
        !domainStorehouseTransferNeedsReconnect(user))
    {
        mapping originalStorehouse = storehouseRecord(state);
        state["port link"] = portName;
        if (setStorehouseInventory(user, location, storehouseRecord(state)))
        {
            ret = persistStorehouseTransfer(user, ({}));
            if (!ret)
            {
                setStorehouseInventory(user, location, originalStorehouse);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int transferDomainStorehouseToPortForPlayer(
    object user, string blueprint, mixed quantity, string location,
    string operationId, string requestedPort)
{
    int ret = 0;
    mapping state = storehouseState(user, location);
    string portName = stringp(requestedPort) ? requestedPort :
        state["port link"];

    if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        playerStorehouseOperationStatus(user, state, operationId,
            "port transfer", blueprint, quantity, location, portName, 0) == 1)
    {
        ret = 1;
    }
    else if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) && state["active"] &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        !playerStorehouseOperationStatus(user, state, operationId,
            "port transfer", blueprint, quantity, location, portName, 0) &&
        stringp(portName) && portName == state["port link"] &&
        validStorehousePortConfiguration(user, location, portName,
            getService("warehouse")) &&
        intp(quantity) && quantity > 0 &&
        getService("warehouse")->isRegisteredWarehouseCommodity(user,
            blueprint) &&
        mappingp(state["inventory"]) &&
        member(state["inventory"], blueprint) &&
        intp(state["inventory"][blueprint]) &&
        state["inventory"][blueprint] >= quantity &&
        function_exists("getWarehouseState", user) &&
        function_exists("setWarehouseState", user))
    {
        object warehouseService = getService("warehouse");
        mapping originalStorehouse = storehouseRecord(state);
        mapping originalWarehouse = user->getWarehouseState(portName);
        mapping inventory = state["inventory"] + ([]);

        if (mappingp(originalWarehouse) &&
            warehouseService->addDomainFacilityStockToWarehouse(user,
                blueprint, quantity, portName))
        {
            inventory[blueprint] -= quantity;
            if (inventory[blueprint] <= 0)
            {
                m_delete(inventory, blueprint);
            }
            state["inventory"] = inventory;
            recordStorehouseOperation(state, operationId, "port transfer",
                blueprint, quantity, location, portName, 0);
            if (setStorehouseInventory(user, location,
                storehouseRecord(state)))
            {
                ret = persistStorehouseTransfer(user, ({}));
                if (!ret)
                {
                    rollbackStorehousePortTransfer(user, location,
                        originalStorehouse, portName, originalWarehouse);
                }
            }
            else
            {
                rollbackStorehousePortTransfer(user, location,
                    originalStorehouse, portName, originalWarehouse);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int transferDomainStorehouseToVehicleForPlayer(object user,
    string blueprint, mixed quantity, string location, string operationId,
    string vehicleId)
{
    int ret = 0;
    mapping state = storehouseState(user, location);

    if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        playerStorehouseOperationStatus(user, state, operationId,
            "vehicle transfer", blueprint, quantity, location, 0,
            vehicleId) == 1)
    {
        ret = 1;
    }
    else if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) && state["active"] &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        !playerStorehouseOperationStatus(user, state, operationId,
            "vehicle transfer", blueprint, quantity, location, 0,
            vehicleId) &&
        intp(quantity) && quantity > 0 &&
        validStorehouseDepositMaterial(user, state, blueprint) &&
        mappingp(state["inventory"]) &&
        member(state["inventory"], blueprint) &&
        intp(state["inventory"][blueprint]) &&
        state["inventory"][blueprint] >= quantity)
    {
        object vehicle = holdingStorehouseVehicle(user, location, vehicleId);
        if (objectp(vehicle) && vehicle->getFreeSpace() >= quantity)
        {
            mapping originalStorehouse = storehouseRecord(state);
            mapping originalCargo = vehicle->getCargo();
            mapping inventory = state["inventory"] + ([]);
            int currentQuantity = vehicle->getCargoQuantity(blueprint);
            int cargoUpdated = vehicle->addCargo(blueprint, quantity) &&
                vehicle->getCargoQuantity(blueprint) ==
                    currentQuantity + quantity;

            if (cargoUpdated)
            {
                inventory[blueprint] -= quantity;
                if (inventory[blueprint] <= 0)
                {
                    m_delete(inventory, blueprint);
                }
                state["inventory"] = inventory;
                recordStorehouseOperation(state, operationId,
                    "vehicle transfer", blueprint, quantity, location, 0,
                    vehicleId);
                if (setStorehouseInventory(user, location,
                    storehouseRecord(state)))
                {
                    ret = persistStorehouseTransfer(user, ({}));
                    if (!ret)
                    {
                        rollbackStorehouseVehicleTransfer(user, location,
                            originalStorehouse, vehicle, originalCargo);
                    }
                }
                else
                {
                    rollbackStorehouseVehicleTransfer(user, location,
                        originalStorehouse, vehicle, originalCargo);
                }
            }
            else
            {
                vehicle->set("cargo", originalCargo);
                if (!cargoMappingsMatch(originalCargo, vehicle->getCargo()))
                {
                    raise_error("Could not restore vehicle cargo after a "
                        "failed domain storehouse transfer.\n");
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasDomainStorehouse(object user, string location)
{
    return objectp(user) &&
        function_exists("getPlayerHoldingLocations", user) &&
        function_exists("hasCompletedDomainStorehouseForService", user) &&
        member(user->getPlayerHoldingLocations(), location) > -1 &&
        user->hasCompletedDomainStorehouseForService(location);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasRetainedDomainStorehouse(object user, string location)
{
    mapping state = storehouseState(user, location);
    return mappingp(state) && !state["active"] &&
        (domainStorehouseUsedSpace(state["inventory"]) > 0 ||
            (mappingp(state["pending selector action"]) &&
                sizeof(state["pending selector action"])));
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainStorehouse(object user, string location)
{
    return storehouseState(user, location);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isDomainStorehouseMaterialAllowed(object user,
    string location, string blueprint)
{
    mapping state = storehouseState(user, location);
    return validStorehouseDepositMaterial(user, state, blueprint);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
public nomask int transferPersonalInventoryToDomainStorehouse(object user,
    string blueprint, mixed quantity, string location, string operationId)
{
    int ret = 0;
    mapping state = storehouseState(user, location);
    mapping personalItems = getService("warehouse")->
        getPersonalWarehouseInventory(user);

    if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        playerStorehouseOperationStatus(user, state, operationId, "deposit",
            blueprint, quantity, location, 0, 0) == 1)
    {
        ret = 1;
    }
    else if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        state["active"] &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        !playerStorehouseOperationStatus(user, state, operationId,
            "deposit", blueprint, quantity, location, 0, 0) &&
        intp(quantity) && quantity > 0 &&
        validStorehouseDepositMaterial(user, state, blueprint) &&
        member(personalItems, blueprint) &&
        personalItems[blueprint] >= quantity)
    {
        mapping originalStorehouse = storehouseRecord(state);
        mapping inventory = state["inventory"] + ([]);
        int used = domainStorehouseUsedSpace(inventory);
        mapping transfer = selectPersonalStorehouseItems(user, blueprint,
            quantity);
        if (used + quantity <= state["capacity"] &&
            transfer["remaining"] == 0 &&
            updateStorehouseDepositStacks(transfer))
        {
            object *removedItems = removedStorehouseDepositStacks(transfer);
            inventory[blueprint] = member(inventory, blueprint) ?
                inventory[blueprint] + quantity : quantity;
            state["inventory"] = inventory;
            recordStorehouseOperation(state, operationId, "deposit",
                blueprint, quantity, location, 0, 0);
            if (setStorehouseInventory(user, location,
                storehouseRecord(state)))
            {
                ret = persistStorehouseTransfer(user, removedItems);
                if (ret)
                {
                    destroyStorehouseDepositStacks(transfer);
                }
                else
                {
                    rollbackStorehouseTransfer(user, location,
                        originalStorehouse, transfer);
                }
            }
            else
            {
                restoreStorehouseDepositStacks(transfer);
            }
        }
        else
        {
            restoreStorehouseDepositStacks(transfer);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int transferDomainStorehouseToPersonalInventory(object user,
    string blueprint, mixed quantity, string location, string operationId)
{
    int ret = 0;
    mapping state = storehouseState(user, location);
    if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        playerStorehouseOperationStatus(user, state, operationId, "withdraw",
            blueprint, quantity, location, 0, 0) == 1)
    {
        ret = 1;
    }
    else if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        !playerStorehouseOperationStatus(user, state, operationId,
            "withdraw", blueprint, quantity, location, 0, 0) &&
        intp(quantity) && quantity > 0 &&
        getService("warehouse")->isRegisteredWarehouseCommodity(user,
            blueprint) &&
        mappingp(state["inventory"]) &&
        member(state["inventory"], blueprint) &&
        intp(state["inventory"][blueprint]) &&
        state["inventory"][blueprint] >= quantity)
    {
        object item = clone_object(blueprint);
        object *noRemovedItems = ({});
        mapping originalStorehouse = storehouseRecord(state);
        mapping inventory = state["inventory"] + ([]);
        if (objectp(item) && item->set("quantity", quantity) &&
            item->query("quantity") == quantity &&
            getService("warehouse")->isEligiblePersonalWarehouseItem(user,
                item) &&
            user->canCarry(item))
        {
            move_object(item, user);
            if (environment(item) == user)
            {
                inventory[blueprint] -= quantity;
                if (inventory[blueprint] <= 0)
                {
                    m_delete(inventory, blueprint);
                }
                state["inventory"] = inventory;
                recordStorehouseOperation(state, operationId, "withdraw",
                    blueprint, quantity, location, 0, 0);
                if (setStorehouseInventory(user, location,
                    storehouseRecord(state)))
                {
                    ret = persistStorehouseTransfer(user, noRemovedItems);
                    if (!ret)
                    {
                        rollbackStorehouseTransfer(user, location,
                            originalStorehouse, 0);
                        destruct(item);
                    }
                }
                else
                {
                    destruct(item);
                }
            }
            else
            {
                destruct(item);
            }
        }
        else if (objectp(item))
        {
            destruct(item);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int acknowledgeDomainStorehouseTransfer(object user,
    string location, string operationId)
{
    int ret = 0;
    mapping state = storehouseState(user, location);
    mapping pending = mappingp(state["pending selector action"]) ?
        state["pending selector action"] : ([]);

    if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        pending["operation id"] == operationId &&
        !domainStorehouseTransferNeedsReconnect(user))
    {
        mapping originalStorehouse = storehouseRecord(state);
        m_delete(state, "pending selector action");
        if (setStorehouseInventory(user, location, storehouseRecord(state)))
        {
            ret = persistStorehouseTransfer(user, ({}));
            if (!ret)
            {
                setStorehouseInventory(user, location, originalStorehouse);
            }
        }
    }
    else if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user))
    {
        mapping receipts = mappingp(state["transfer receipts"]) ?
            state["transfer receipts"] : ([]);
        mapping receipt = receipts[operationId];
        ret = mappingp(receipt) && receipt["status"] == "committed" &&
            receipt["location"] == location;
    }
    return ret;
}
