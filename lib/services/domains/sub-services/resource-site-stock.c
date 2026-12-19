//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int playerOwnsStockHolding(object player,
    string location)
{
    return objectp(player) &&
        member(player->getPlayerHoldingLocations(), location) > -1;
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
private nomask mapping getFacilityStockWorkOrder(mapping holdings,
    string location, string siteIdentity)
{
    mapping ret = 0;
    if (stringp(siteIdentity) &&
        mappingp(holdings[location]["resource site work orders"]))
    {
        ret = holdings[location]["resource site work orders"][siteIdentity];
    }
    else if (mappingp(holdings[location]["facility work orders"]))
    {
        ret = holdings[location]["facility work orders"]
            ["mining company"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping seasonalProductionClockState(mapping workOrder)
{
    return ([
        "had world minute": member(workOrder,
            "last processed world minute"),
        "world minute": workOrder["last processed world minute"],
        "had progress": member(workOrder, "seasonal cycle progress"),
        "progress": workOrder["seasonal cycle progress"]
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask void resetSeasonalProductionClock(mapping workOrder)
{
    if (pointerp(workOrder["seasons"]) && sizeof(workOrder["seasons"]))
    {
        object environmentService = getService("environment");
        if (!objectp(environmentService) ||
            !function_exists("worldMinute", environmentService))
        {
            raise_error("Could not reset seasonal resource site clock.\n");
        }
        workOrder["last processed world minute"] =
            environmentService->worldMinute();
        workOrder["seasonal cycle progress"] = 0;
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreSeasonalProductionClock(mapping workOrder,
    mapping state)
{
    if (state["had world minute"])
    {
        workOrder["last processed world minute"] = state["world minute"];
    }
    else
    {
        m_delete(workOrder, "last processed world minute");
    }
    if (state["had progress"])
    {
        workOrder["seasonal cycle progress"] = state["progress"];
    }
    else
    {
        m_delete(workOrder, "seasonal cycle progress");
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validFacilityPortConfiguration(object player,
    string location, string portName, object warehouseService)
{
    return playerOwnsStockHolding(player, location) &&
        objectp(warehouseService) &&
        warehouseService->hasWarehouseAtLocation(player, portName) &&
        warehouseService->getWarehouseLeaseStatus(player,
            portName)["active"] &&
        isRegisteredDomainPort(portName);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validFacilityStockTransfer(object player,
    mapping workOrder, object warehouseService, string itemBlueprint,
    int quantity)
{
    return mappingp(workOrder) && objectp(warehouseService) &&
        itemBlueprint == workOrder["product"] &&
        intp(workOrder["stock"]) && workOrder["stock"] >= quantity &&
        stringp(workOrder["port link"]) &&
        warehouseService->hasWarehouseAtLocation(player,
            workOrder["port link"]) &&
        warehouseService->getWarehouseLeaseStatus(player,
            workOrder["port link"])["active"] &&
        isRegisteredDomainPort(workOrder["port link"]) &&
        warehouseService->isRegisteredWarehouseCommodity(player,
            itemBlueprint);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int rollbackFacilityStockTransfer(object player,
    mapping workOrder, object warehouseService, string itemBlueprint,
    int quantity, string portName, int originalStock,
    int resetProductionClock, mixed originalLastProcessed, mapping receipts,
    string transferId, int hadReceipts, mapping seasonalClock)
{
    int rolledBack = 0;
    workOrder["stock"] = originalStock;
    if (resetProductionClock)
    {
        workOrder["last processed"] = originalLastProcessed;
    }
    restoreSeasonalProductionClock(workOrder, seasonalClock);
    m_delete(receipts, transferId);
    if (!hadReceipts && !sizeof(receipts))
    {
        m_delete(workOrder, "stock transfer receipts");
    }
    rolledBack = warehouseService->removeFromWarehouse(player,
        itemBlueprint, quantity, portName);
    if (!rolledBack)
    {
        raise_error("Could not roll back an unsaved domain stock "
            "transfer.\n");
    }
    return rolledBack;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping applyFacilityStockTransfer(mapping workOrder,
    string itemBlueprint, int quantity, string transferId)
{
    mapping ret = ([
        "receipts": mappingp(workOrder["stock transfer receipts"]) ?
            workOrder["stock transfer receipts"] : ([]),
        "stock": workOrder["stock"],
        "reset production clock": intp(workOrder["last processed"]),
        "last processed": intp(workOrder["last processed"]) ?
            workOrder["last processed"] : 0,
        "had receipts": mappingp(workOrder["stock transfer receipts"]),
        "seasonal clock": seasonalProductionClockState(workOrder)
    ]);

    workOrder["stock"] -= quantity;
    if (ret["reset production clock"])
    {
        workOrder["last processed"] = time();
    }
    resetSeasonalProductionClock(workOrder);
    if (!ret["had receipts"])
    {
        workOrder["stock transfer receipts"] = ret["receipts"];
    }
    ret["receipts"][transferId] = ([
        "item": itemBlueprint,
        "quantity": quantity,
        "port": workOrder["port link"],
        "transferred": time()
    ]);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int commitFacilityStockTransfer(object player,
    mapping workOrder, object warehouseService, string itemBlueprint,
    int quantity, string transferId)
{
    int ret = 0;
    string portName = workOrder["port link"];
    if (warehouseService->addDomainFacilityStockToWarehouse(player,
        itemBlueprint, quantity, portName))
    {
        mapping state = applyFacilityStockTransfer(workOrder,
            itemBlueprint, quantity, transferId);
        if (player->persistDomainStockStateForService())
        {
            ret = 1;
        }
        else
        {
            rollbackFacilityStockTransfer(player, workOrder, warehouseService,
                itemBlueprint, quantity, portName, state["stock"],
                state["reset production clock"], state["last processed"],
                state["receipts"], transferId, state["had receipts"],
                state["seasonal clock"]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int configureFacilityWorkOrderPort(object player,
    mapping workOrder, string portName)
{
    int ret = 0;
    if (mappingp(workOrder))
    {
        mixed originalPort = workOrder["port link"];
        int hadPort = member(workOrder, "port link");
        workOrder["port link"] = portName;
        if (player->persistDomainStockStateForService())
        {
            ret = 1;
        }
        else if (hadPort)
        {
            workOrder["port link"] = originalPort;
        }
        else
        {
            m_delete(workOrder, "port link");
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int configureDomainFacilityPortForPlayer(
    object player, string location, string portName, string siteIdentity)
{
    int ret = 0;
    object warehouseService = getService("warehouse");
    if (validFacilityPortConfiguration(player, location, portName,
        warehouseService))
    {
        mapping holdings = player->getDomainHoldingsForService();
        getService("dueWork")->initializeDomainFacilityWorkOrders(holdings,
            time());
        ret = configureFacilityWorkOrderPort(player,
            getFacilityStockWorkOrder(holdings, location, siteIdentity),
            portName);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int facilityStockTransferReceiptMatches(mapping workOrder,
    string transferId, string itemBlueprint, int quantity)
{
    int ret = 0;
    mapping receipts = mappingp(workOrder["stock transfer receipts"]) ?
        workOrder["stock transfer receipts"] : ([]);
    if (member(receipts, transferId))
    {
        mapping receipt = receipts[transferId];
        ret = mappingp(receipt) && receipt["item"] == itemBlueprint &&
            receipt["quantity"] == quantity;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int completeFacilityStockTransfer(object player,
    mapping workOrder, object warehouseService, string itemBlueprint,
    int quantity, string transferId)
{
    int ret = 0;
    mapping receipts = mappingp(workOrder["stock transfer receipts"]) ?
        workOrder["stock transfer receipts"] : ([]);
    if (facilityStockTransferReceiptMatches(workOrder, transferId,
        itemBlueprint, quantity))
    {
        ret = 1;
    }
    else if (!member(receipts, transferId) &&
        validFacilityStockTransfer(player, workOrder, warehouseService,
            itemBlueprint, quantity))
    {
        ret = commitFacilityStockTransfer(player, workOrder,
            warehouseService, itemBlueprint, quantity, transferId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validFacilityStockTransferRequest(object player,
    string location, string itemBlueprint, int quantity, string transferId,
    object warehouseService)
{
    return playerOwnsStockHolding(player, location) &&
        intp(quantity) && quantity > 0 && stringp(itemBlueprint) &&
        sizeof(itemBlueprint) && stringp(transferId) &&
        sizeof(transferId) && sizeof(transferId) <= 128 &&
        objectp(warehouseService);
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int transferDomainFacilityStockToPortForPlayer(
    object player, string location, string itemBlueprint, int quantity,
    string transferId, string siteIdentity)
{
    int ret = 0;
    object warehouseService = getService("warehouse");
    if (validFacilityStockTransferRequest(player, location, itemBlueprint,
        quantity, transferId, warehouseService))
    {
        mapping holdings = player->getDomainHoldingsForService();
        getService("dueWork")->initializeDomainFacilityWorkOrders(holdings,
            time());
        mapping workOrder = getFacilityStockWorkOrder(holdings, location,
            siteIdentity);
        if (mappingp(workOrder))
        {
            ret = completeFacilityStockTransfer(player, workOrder,
                warehouseService, itemBlueprint, quantity, transferId);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int facilityStorehouseReceiptStatus(mapping workOrder,
    string transferId, string itemBlueprint, int quantity, string location)
{
    int ret = 0;
    mapping receipts =
        mappingp(workOrder["storehouse transfer receipts"]) ?
        workOrder["storehouse transfer receipts"] : ([]);
    if (member(receipts, transferId))
    {
        mapping receipt = receipts[transferId];
        ret = mappingp(receipt) && receipt["item"] == itemBlueprint &&
            receipt["quantity"] == quantity &&
            receipt["location"] == location ? 1 : -1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void recordFacilityStorehouseTransfer(mapping workOrder,
    string transferId, string itemBlueprint, int quantity, string location)
{
    mapping receipts =
        mappingp(workOrder["storehouse transfer receipts"]) ?
        workOrder["storehouse transfer receipts"] + ([]) : ([]);
    string *order =
        pointerp(workOrder["storehouse transfer receipt order"]) ?
        workOrder["storehouse transfer receipt order"] + ({}) : ({});

    receipts[transferId] = ([
        "item": itemBlueprint,
        "quantity": quantity,
        "location": location,
        "destination": "domain storehouse",
        "transferred": time()
    ]);
    order += ({ transferId });
    while (sizeof(order) > 64)
    {
        m_delete(receipts, order[0]);
        order = order[1..];
    }
    workOrder["storehouse transfer receipts"] = receipts;
    workOrder["storehouse transfer receipt order"] = order;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int rollbackFacilityStorehouseTransfer(object player,
    string location, mapping originalStorehouse, mapping workOrder,
    int originalStock, int hadLastProcessed, mixed originalLastProcessed,
    int hadReceipts, mapping originalReceipts, int hadReceiptOrder,
    string *originalReceiptOrder, mapping seasonalClock)
{
    int ret = player->setDomainStorehouseInventoryForService(location,
        originalStorehouse);
    workOrder["stock"] = originalStock;
    if (hadLastProcessed)
    {
        workOrder["last processed"] = originalLastProcessed;
    }
    else
    {
        m_delete(workOrder, "last processed");
    }
    restoreSeasonalProductionClock(workOrder, seasonalClock);
    if (hadReceipts)
    {
        workOrder["storehouse transfer receipts"] = originalReceipts;
    }
    else
    {
        m_delete(workOrder, "storehouse transfer receipts");
    }
    if (hadReceiptOrder)
    {
        workOrder["storehouse transfer receipt order"] =
            originalReceiptOrder;
    }
    else
    {
        m_delete(workOrder, "storehouse transfer receipt order");
    }
    if (!ret)
    {
        raise_error("Could not roll back an unsaved domain storehouse "
            "production transfer.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int commitFacilityStorehouseTransfer(object player,
    string location, mapping workOrder, string itemBlueprint, int quantity,
    string transferId, mapping storehouse)
{
    int ret = 0;
    int capacity = storehouse["capacity"];
    mapping inventory = storehouse["inventory"] + ([]);
    int used = 0;
    foreach (string blueprint, mixed storedQuantity in inventory)
    {
        if (intp(storedQuantity) && storedQuantity > 0)
        {
            used += storedQuantity;
        }
    }

    if (used + quantity <= capacity)
    {
        mapping originalStorehouse = storehouse + ([]);
        originalStorehouse["inventory"] = inventory + ([]);
        m_delete(originalStorehouse, "active");
        m_delete(originalStorehouse, "capacity");

        mapping originalReceipts =
            mappingp(workOrder["storehouse transfer receipts"]) ?
            workOrder["storehouse transfer receipts"] + ([]) : ([]);
        string *originalReceiptOrder =
            pointerp(workOrder["storehouse transfer receipt order"]) ?
            workOrder["storehouse transfer receipt order"] + ({}) : ({});
        int hadReceipts =
            mappingp(workOrder["storehouse transfer receipts"]);
        int hadReceiptOrder =
            pointerp(workOrder["storehouse transfer receipt order"]);
        int hadLastProcessed = member(workOrder, "last processed");
        mixed originalLastProcessed = workOrder["last processed"];
        mapping originalSeasonalClock =
            seasonalProductionClockState(workOrder);
        int originalStock = workOrder["stock"];

        inventory[itemBlueprint] = member(inventory, itemBlueprint) ?
            inventory[itemBlueprint] + quantity : quantity;
        storehouse["inventory"] = inventory;
        m_delete(storehouse, "active");
        m_delete(storehouse, "capacity");
        if (player->setDomainStorehouseInventoryForService(location,
            storehouse))
        {
            workOrder["stock"] -= quantity;
            if (hadLastProcessed && intp(originalLastProcessed))
            {
                workOrder["last processed"] = time();
            }
            resetSeasonalProductionClock(workOrder);
            recordFacilityStorehouseTransfer(workOrder, transferId,
                itemBlueprint, quantity, location);
            ret = player->persistDomainStockStateForService();
            if (!ret)
            {
                rollbackFacilityStorehouseTransfer(player, location,
                    originalStorehouse, workOrder, originalStock,
                    hadLastProcessed, originalLastProcessed, hadReceipts,
                    originalReceipts, hadReceiptOrder,
                    originalReceiptOrder, originalSeasonalClock);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int transferDomainFacilityStockToStorehouseForPlayer(
    object player, string location, string itemBlueprint, int quantity,
    string transferId, string siteIdentity)
{
    int ret = 0;
    object warehouseService = getService("warehouse");
    if (playerOwnsStockHolding(player, location) &&
        intp(quantity) && quantity > 0 && stringp(itemBlueprint) &&
        sizeof(itemBlueprint) && stringp(transferId) &&
        sizeof(transferId) && sizeof(transferId) <= 128 &&
        objectp(warehouseService))
    {
        mapping holdings = player->getDomainHoldingsForService();
        getService("dueWork")->initializeDomainFacilityWorkOrders(holdings,
            time());
        mapping workOrder = getFacilityStockWorkOrder(holdings, location,
            siteIdentity);
        mapping storehouse = this_object()->getDomainStorehouse(player,
            location);
        int receiptStatus = mappingp(workOrder) ?
            facilityStorehouseReceiptStatus(workOrder, transferId,
                itemBlueprint, quantity, location) : 0;

        if (receiptStatus == 1)
        {
            ret = 1;
        }
        else if (!receiptStatus && mappingp(workOrder) &&
            itemBlueprint == workOrder["product"] &&
            intp(workOrder["stock"]) && workOrder["stock"] >= quantity &&
            mappingp(storehouse) && storehouse["active"] &&
            intp(storehouse["capacity"]) &&
            mappingp(storehouse["inventory"]) &&
            warehouseService->isRegisteredWarehouseCommodity(player,
                itemBlueprint))
        {
            ret = commitFacilityStorehouseTransfer(player, location,
                workOrder, itemBlueprint, quantity, transferId,
                storehouse);
        }
    }
    return ret;
}
