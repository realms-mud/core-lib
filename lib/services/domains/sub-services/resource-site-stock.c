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
    string transferId, int hadReceipts)
{
    int rolledBack = 0;
    workOrder["stock"] = originalStock;
    if (resetProductionClock)
    {
        workOrder["last processed"] = originalLastProcessed;
    }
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
        "had receipts": mappingp(workOrder["stock transfer receipts"])
    ]);

    workOrder["stock"] -= quantity;
    if (ret["reset production clock"])
    {
        workOrder["last processed"] = time();
    }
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
                state["receipts"], transferId, state["had receipts"]);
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
