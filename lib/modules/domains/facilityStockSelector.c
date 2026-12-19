//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private string SiteIdentity;
private int Mode;

/////////////////////////////////////////////////////////////////////////////
public nomask void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setResourceSiteIdentity(string siteIdentity)
{
    SiteIdentity = siteIdentity;
    Type = stringp(SiteIdentity) && sizeof(SiteIdentity) ?
        "Resource Site Stock" : "Mining Company Stock";
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 1;
    AllowAbort = 1;
    Mode = 0;
    Description = stringp(SiteIdentity) ?
        "Resource Site Stock Management" : "Mining Company Stock Management";
    Type = stringp(SiteIdentity) ?
        "Resource Site Stock" : "Mining Company Stock";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping workOrder()
{
    mapping ret = ([]);

    if (User && stringp(Location) &&
        member(User->getPlayerHoldingLocations(), Location) > -1)
    {
        ret = stringp(SiteIdentity) ?
            User->getDomainResourceSiteWorkOrder(Location, SiteIdentity) :
            User->getDomainFacilityWorkOrder(Location);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int warehouseCanReceive(string portName)
{
    int ret = 0;
    object warehouseService = getService("warehouse");
    if (User && warehouseService->hasWarehouseAtLocation(User, portName) &&
        warehouseService->getWarehouseLeaseStatus(User, portName)["active"])
    {
        mapping warehouse = User->getWarehouse(portName);
        mapping inventory = mappingp(warehouse["inventory"]) ?
            warehouse["inventory"] : ([]);
        int used = 0;

        foreach (string item in m_indices(inventory))
        {
            if (intp(inventory[item]) && inventory[item] > 0)
            {
                used += inventory[item];
            }
        }
        ret = intp(warehouse["capacity"]) &&
            used < warehouse["capacity"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping availablePortNames()
{
    mapping ret = ([]);
    object tradingService = getService("trading");

    if (User && objectp(tradingService) &&
        function_exists("getAvailablePorts", tradingService))
    {
        foreach (object port in tradingService->getAvailablePorts())
        {
            if (objectp(port) && function_exists("isPort", port) &&
                port->isPort() && function_exists("getPortName", port) &&
                function_exists("getPortAnchor", port) &&
                stringp(port->getPortAnchor()) &&
                sizeof(port->getPortAnchor()) &&
                getService("warehouse")->hasWarehouseAtLocation(User,
                    port->getPortName()) &&
                getService("warehouse")->getWarehouseLeaseStatus(User,
                    port->getPortName())["active"])
            {
                ret[port->getPortName()] = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int transferCapacity(string portName, mapping order)
{
    int ret = 0;

    if (mappingp(order) && intp(order["stock"]) &&
        order["stock"] > 0 && warehouseCanReceive(portName))
    {
        mapping warehouse = User->getWarehouse(portName);
        mapping inventory = mappingp(warehouse["inventory"]) ?
            warehouse["inventory"] : ([]);
        int used = 0;

        foreach (string item in m_indices(inventory))
        {
            if (intp(inventory[item]) && inventory[item] > 0)
            {
                used += inventory[item];
            }
        }
        ret = used < warehouse["capacity"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int storehouseTransferCapacity(mapping order)
{
    int ret = 0;
    mapping storehouse =
        getService("domain")->getDomainStorehouse(User, Location);
    if (mappingp(order) && intp(order["stock"]) &&
        order["stock"] > 0 && mappingp(storehouse) &&
        storehouse["active"] && intp(storehouse["capacity"]) &&
        mappingp(storehouse["inventory"]) &&
        getService("warehouse")->isRegisteredWarehouseCommodity(User,
            order["product"]))
    {
        int used = 0;
        foreach (string blueprint, mixed quantity
            in storehouse["inventory"])
        {
            if (intp(quantity) && quantity > 0)
            {
                used += quantity;
            }
        }
        ret = storehouse["capacity"] - used;
        if (ret > order["stock"])
        {
            ret = order["stock"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    mapping order = workOrder();

    if (Mode == 1)
    {
        Description = stringp(SiteIdentity) ?
            "Select an authorized port warehouse for this resource site." :
            "Select an authorized port warehouse for this mine.";
        int counter = 1;
        foreach (string portName in sort_array(
            m_indices(availablePortNames()), (: $1 > $2 :)))
        {
            Data[to_string(counter++)] = ([
                "name": portName,
                "type": "port",
                "port": portName,
                "description": sprintf("Link resource output to %s.",
                    portName),
                "canShow": 1
            ]);
        }
        if (counter == 1)
        {
            Description = "No authorized port warehouses are available. "
                "Lease a warehouse at an authored port first.";
        }
        Data[to_string(counter)] = ([
            "name": "Cancel",
            "type": "cancel",
            "description": "Return to stock management.",
            "canShow": 1
        ]);
    }
    else if (Mode == 2)
    {
        string portName = mappingp(order) ? order["port link"] : 0;
        int maxQuantity = mappingp(order) && intp(order["stock"]) ?
            order["stock"] : 0;
        if (getService("warehouse")->hasWarehouseAtLocation(User,
            portName) &&
            getService("warehouse")->getWarehouseLeaseStatus(User,
                portName)["active"])
        {
            mapping warehouse = User->getWarehouse(portName);
            mapping inventory = mappingp(warehouse["inventory"]) ?
                warehouse["inventory"] : ([]);
            int used = 0;
            foreach (string item in m_indices(inventory))
            {
                if (intp(inventory[item]) && inventory[item] > 0)
                {
                    used += inventory[item];
                }
            }
            int free = warehouse["capacity"] - used;
            if (maxQuantity > free)
            {
                maxQuantity = free;
            }
        }
        else
        {
            maxQuantity = 0;
        }

        Description = sprintf("Choose a quantity to transfer to %s.",
            stringp(portName) ? portName : "the linked warehouse");
        int counter = 1;
        int *quantities = sort_array(m_indices(mkmapping(
            ({ 1, 5, 10, maxQuantity }))), (: $1 > $2 :));
        foreach (int quantity in quantities)
        {
            if (quantity > 0 && quantity <= maxQuantity)
            {
                Data[to_string(counter++)] = ([
                    "name": sprintf("%d unit%s", quantity,
                        quantity == 1 ? "" : "s"),
                    "type": "quantity",
                    "quantity": quantity,
                    "description": sprintf("Transfer %d units.", quantity),
                    "canShow": 1
                ]);
            }
        }
        Data[to_string(counter)] = ([
            "name": "Cancel",
            "type": "cancel",
            "description": "Return to stock management.",
            "canShow": 1
        ]);
    }
    else if (Mode == 3)
    {
        int maxQuantity = storehouseTransferCapacity(order);
        Description = "Choose a quantity to transfer into the completed "
            "domain storehouse.";
        int counter = 1;
        int *quantities = sort_array(m_indices(mkmapping(
            ({ 1, 5, 10, maxQuantity }))), (: $1 > $2 :));
        foreach (int quantity in quantities)
        {
            if (quantity > 0 && quantity <= maxQuantity)
            {
                Data[to_string(counter++)] = ([
                    "name": sprintf("%d unit%s", quantity,
                        quantity == 1 ? "" : "s"),
                    "type": "storehouse quantity",
                    "quantity": quantity,
                    "description": sprintf("Transfer %d units.", quantity),
                    "canShow": 1
                ]);
            }
        }
        Data[to_string(counter)] = ([
            "name": "Cancel",
            "type": "cancel",
            "description": "Return to stock management.",
            "canShow": 1
        ]);
    }
    else
    {
        Description = sprintf("%s stock at %s.",
            stringp(SiteIdentity) ? "Resource site" : "Mining company",
            Location);
        if (mappingp(order) && sizeof(order))
        {
            string portName = stringp(order["port link"]) ?
                order["port link"] : "not configured";
            Data["1"] = ([
                "name": "Review Stock and Port Link",
                "type": "status",
                "description": sprintf("Product: %s\nStock: %d/%d\n"
                    "Port warehouse: %s\n",
                    order["product"], order["stock"], order["capacity"],
                    portName),
                "canShow": 1
            ]);
            Data["2"] = ([
                "name": "Configure Port Warehouse Link",
                "type": "configure",
                "description": "Choose an existing authorized port warehouse "
                    "as the destination for this stock.",
                "canShow": 1
            ]);
            Data["3"] = ([
                "name": "Transfer Stock to Port Warehouse",
                "type": "transfer",
                "description": "Move this stock into the linked warehouse.",
                "canShow": transferCapacity(portName, order)
            ]);
            Data["4"] = ([
                "name": "Transfer Stock to Domain Storehouse",
                "type": "storehouse transfer",
                "description": "Move this stock into the completed "
                    "holding storehouse.",
                "canShow": storehouseTransferCapacity(order) > 0
            ]);
            Data["5"] = ([
                "name": "Return to Staff Duties",
                "type": "exit",
                "description": "Return to the holding task menu.",
                "canShow": 1
            ]);
        }
        else
        {
            Description = "This holding has no active stock work order.";
            Data["1"] = ([
                "name": "Return to Staff Duties",
                "type": "exit",
                "description": "Return to the holding task menu.",
                "canShow": 1
            ]);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private void showTransferResult(int succeeded, string item, int quantity)
{
    string message = succeeded ?
        sprintf("Transferred %d units of %s to the port warehouse.\n",
            quantity, item) :
        "The stock transfer could not be completed; no stock was moved.\n";
    tell_object(User, message);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;

    if (User && member(Data, selection))
    {
        string type = Data[selection]["type"];
        ret = (type == "exit");

        if (type == "cancel")
        {
            Mode = 0;
            setUpUserForSelection();
            ret = 0;
        }
        else if (!ret && Data[selection]["canShow"])
        {
            if (type == "status")
            {
                tell_object(User, Data[selection]["description"]);
            }
            else if (type == "configure")
            {
                Mode = 1;
                setUpUserForSelection();
            }
            else if (type == "transfer")
            {
                Mode = 2;
                setUpUserForSelection();
            }
            else if (type == "storehouse transfer")
            {
                Mode = 3;
                setUpUserForSelection();
            }
            else if (type == "port")
            {
                if (member(availablePortNames(),
                    Data[selection]["port"]) &&
                    getService("domain")->configureDomainFacilityPortForPlayer(
                        User, Location,
                        Data[selection]["port"], SiteIdentity))
                {
                    tell_object(User, sprintf("Linked this stock source to "
                        "the %s warehouse.\n",
                        Data[selection]["port"]));
                }
                else
                {
                    tell_object(User, "That port warehouse is not "
                        "authorized or could not be saved.\n");
                }
                Mode = 0;
                setUpUserForSelection();
            }
            else if (type == "quantity")
            {
                mapping order = workOrder();
                string requestId = sprintf("domain-stock:%s:%d:%d",
                    Location, time(), random(1000000000));
                int quantity = Data[selection]["quantity"];
                int transferred = mappingp(order) &&
                    getService("domain")->transferDomainFacilityStockToPortForPlayer(
                        User, Location, order["product"], quantity,
                        requestId, SiteIdentity);
                showTransferResult(transferred,
                    mappingp(order) ? order["product"] : "", quantity);
                if (transferred)
                {
                    string eventName = stringp(SiteIdentity) ?
                        "onResourceSiteStockTransferred" :
                        "onMiningStockTransferred";
                    catch(User->notifyCustomEvent(eventName); nolog);
                }
                Mode = 0;
                setUpUserForSelection();
            }
            else if (type == "storehouse quantity")
            {
                mapping order = workOrder();
                string requestId = sprintf("domain-stock:%s:%d:%d",
                    Location, time(), random(1000000000));
                int quantity = Data[selection]["quantity"];
                int transferred = mappingp(order) &&
                    getService("domain")->
                        transferDomainFacilityStockToStorehouseForPlayer(
                            User, Location, order["product"], quantity,
                            requestId, SiteIdentity);
                string item = mappingp(order) ? order["product"] : "";
                tell_object(User, transferred ?
                    sprintf("Transferred %d units of %s to the domain "
                        "storehouse.\n", quantity, item) :
                    "The stock transfer could not be completed; no stock "
                    "was moved.\n");
                if (transferred)
                {
                    string eventName = stringp(SiteIdentity) ?
                        "onResourceSiteStockTransferred" :
                        "onMiningStockTransferred";
                    catch(User->notifyCustomEvent(eventName); nolog);
                }
                Mode = 0;
                setUpUserForSelection();
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    if (User)
    {
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}
