//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object SubselectorObj;
private object Port;

/////////////////////////////////////////////////////////////////////////////
public void setPort(object port)
{
    Port = port;
}

/////////////////////////////////////////////////////////////////////////////
private string portName()
{
    string result = "Unknown Port";
    if (objectp(Port) && stringp(Port->getPortName()))
    {
        result = Port->getPortName();
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private void displayWarehouseStatus()
{
    mapping warehouse = User->getWarehouse(portName());
    mapping inventory = mappingp(warehouse["inventory"]) ?
        warehouse["inventory"] : ([]);
    object warehouseService = getService("warehouse");
    mapping lease = warehouseService->getWarehouseLeaseStatus(User,
        portName());
    string colorConfig = User->colorConfiguration();

    object commandsService = getService("commands");
    string charset = User->charsetConfiguration();
    string warehouseDisplay = commandsService->buildBanner(colorConfig,
        charset, "top", sprintf("%s Warehouse", portName()));

    int used = 0;
    foreach (string item in m_indices(inventory))
    {
        if (intp(inventory[item]) && inventory[item] > 0)
        {
            used += inventory[item];
        }
    }

    string leaseStatus = "No warehouse lease at this port.";
    if (lease["active"])
    {
        leaseStatus = sprintf("Lease active until %s.",
            ctime(lease["expiry"]));
        warehouseDisplay += commandsService->banneredContent(colorConfig,
            charset, configuration->decorate("Capacity: ",
                "field header", "research", colorConfig) +
            configuration->decorate(sprintf("%d/%d units used", used,
                warehouse["capacity"]), "field data", "research",
                colorConfig) +
            configuration->decorate("     Space Available: ",
                "field header", "research", colorConfig) +
            configuration->decorate(sprintf("%d units",
                warehouse["capacity"] - used), "field data", "research",
                colorConfig));
    }
    else if (lease["exists"])
    {
        leaseStatus = sprintf("Lease expired on %s. Stored goods are kept; "
            "transfers are blocked until renewal.", ctime(lease["expiry"]));
    }
    warehouseDisplay += commandsService->banneredContent(colorConfig,
        charset, configuration->decorate("Lease: ", "field header",
            "research", colorConfig) +
        configuration->decorate(leaseStatus, "field data", "research",
            colorConfig));

    if (lease["exists"] && sizeof(inventory))
    {
        warehouseDisplay += commandsService->banneredContent(colorConfig,
            charset, configuration->decorate("Stored Inventory:",
                "field header", "research", colorConfig));

        foreach (string item in m_indices(inventory))
        {
            object itemObj = load_object(item);
            string itemName = itemObj ? itemObj->query("name") : item;
            string itemLine = configuration->decorate(
                sprintf("  %-30s: ", itemName), "choice enabled", "selector",
                colorConfig) +
                configuration->decorate(sprintf("%d units",
                    inventory[item]), "data", "selector", colorConfig);

            warehouseDisplay += commandsService->banneredContent(colorConfig,
                charset, itemLine);
        }
    }
    else if (lease["exists"])
    {
        warehouseDisplay += commandsService->banneredContent(colorConfig,
            charset, configuration->decorate("Warehouse is empty.", "note",
                "selector", colorConfig));
    }

    warehouseDisplay += commandsService->buildBanner(colorConfig, charset,
        "bottom", "-");
    tell_object(User, warehouseDisplay);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 1;
    AllowAbort = 1;
    Description = "Warehouse Management";
    Type = "Warehouse";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    object warehouseService = getService("warehouse");
    mapping leaseStatus = warehouseService->getWarehouseLeaseStatus(User,
        portName());
    int active = leaseStatus["active"];
    Data["1"] = ([
        "name": "View Warehouse Status",
        "type": "status",
        "description": "Display inventory and unit capacity at this port.",
        "canShow": 1
    ]);
    Data["2"] = ([
        "name": "Transfer Cargo Between Warehouse and Vehicle",
        "type": "transfer",
        "description": "Move cargo between your warehouse and local vehicles.",
        "canShow": active
    ]);
    Data["3"] = ([
        "name": "Transfer Personal Inventory",
        "type": "personal transfer",
        "description": "Deposit or withdraw eligible personal commodities.",
        "canShow": active
    ]);
    Data["4"] = ([
        "name": leaseStatus["exists"] ?
            sprintf("Renew Warehouse Lease (%d for 30 days)",
                leaseStatus["fee"]) :
            sprintf("Lease Warehouse (%d for 30 days)",
                leaseStatus["fee"]),
        "type": "lease",
        "description": "Pay the fixed fee for 30 days of storage here.",
        "canShow": 1
    ]);
    Data["5"] = ([
        "name": "Return to Trading Menu",
        "type": "exit",
        "description": "Return to the main trading menu.",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;

    if (User && member(Data, selection))
    {
        string type = Data[selection]["type"];
        ret = (type == "exit");

        if (!ret && Data[selection]["canShow"])
        {
            if (type == "status")
            {
                displayWarehouseStatus();
            }
            else if (type == "transfer")
            {
                SubselectorObj = clone_object(
                    "/lib/modules/domains/trading/selectors/"
                    "warehouseTransferSelector.c");
                SubselectorObj->setPort(Port);
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
            else if (type == "personal transfer")
            {
                SubselectorObj = clone_object(
                    "/lib/modules/domains/trading/selectors/"
                    "warehousePersonalTransferSelector.c");
                SubselectorObj->setPort(Port);
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
            else if (type == "lease")
            {
                object warehouseService = getService("warehouse");
                if (warehouseService->leaseWarehouse(User, portName()))
                {
                    mapping renewed =
                        warehouseService->getWarehouseLeaseStatus(User,
                            portName());
                    tell_object(User, sprintf(
                        "Warehouse lease is active until %s.",
                        ctime(renewed["expiry"])));
                }
                else if (User->getCash() <
                    warehouseService->warehouseLeaseFee())
                {
                    tell_object(User, sprintf(
                        "A warehouse lease costs %d cash. You do not have "
                        "enough available.",
                        warehouseService->warehouseLeaseFee()));
                }
                else
                {
                    tell_object(User,
                        "The warehouse lease could not be saved. No fee "
                        "was charged.");
                }
                setUpUserForSelection();
                tell_object(User, displayMessage());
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
        setUpUserForSelection();
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay()
{
    return objectp(SubselectorObj);
}

/////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice)
{
    string displayType = Data[choice]["canShow"] ?
        "choice enabled" : "choice disabled";
    string colorConfig = User->colorConfiguration();

    return sprintf("%s[%s]%s - %s%s",
        (NumColumns < 3) ? "    " : "",
        configuration->decorate("%s", "number", "selector", colorConfig),
        padSelectionDisplay(choice),
        configuration->decorate("%-30s", displayType, "selector",
            colorConfig),
        displayDetails(choice));
}
