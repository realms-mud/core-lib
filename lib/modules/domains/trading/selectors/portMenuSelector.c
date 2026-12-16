//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object Port;
private object SubselectorObj;

/////////////////////////////////////////////////////////////////////////////
private nomask int userIsAtPort()
{
    int ret = 0;
    if (objectp(User) && objectp(Port) &&
        function_exists("getCurrentLocation", User) &&
        function_exists("getPortName", Port))
    {
        string location = User->getCurrentLocation();
        string portName = Port->getPortName();
        ret = stringp(location) && stringp(portName) &&
            lower_case(location) == lower_case(portName);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string portAccessMessage(string portName)
{
    return sprintf("You must be at %s to use its services.", portName);
}

/////////////////////////////////////////////////////////////////////////////
public void setPort(object port)
{
    Port = port;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Select a task";
    Type = "Port Menu";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    int counter = 1;

    string portName = objectp(Port) ? Port->getPortName() : "Unknown Port";
    int atPort = userIsAtPort();
    string accessDescription = atPort ? "" :
        portAccessMessage(portName);
    Description = atPort ? "Select a task" :
        sprintf("Travel to %s before using its services.", portName);

    Data[to_string(counter++)] = ([
        "name": sprintf("Buy Goods at %s", portName),
        "type": "buy",
        "description": atPort ?
            "Purchase goods for your vehicles or warehouse at this port." :
            accessDescription,
        "canShow": atPort
    ]);
    Data[to_string(counter++)] = ([
        "name": sprintf("Sell Goods at %s", portName),
        "type": "sell",
        "description": atPort ?
            "Sell goods from your vehicles or warehouse at this port." :
            accessDescription,
        "canShow": atPort
    ]);
    Data[to_string(counter++)] = ([
        "name": sprintf("Manage Warehouse at %s", portName),
        "type": "warehouse",
        "description": atPort ?
            "Transfer cargo between your vehicles and warehouse at this "
                "port." : accessDescription,
        "canShow": atPort
    ]);
    mapping orders = getService("trading")->
        getRecurringLocalMarketOrders(User, portName);
    if (objectp(Port) &&
        ((function_exists("hasLocalMarket", Port) &&
            Port->hasLocalMarket()) || sizeof(orders) > 0))
    {
        mapping lease = getService("warehouse")->
            getWarehouseLeaseStatus(User, portName);
        Data[to_string(counter++)] = ([
            "name": sprintf("Recurring Local-Market Orders at %s",
                portName),
            "type": "recurring market orders",
            "description": "Create or manage bounded warehouse-only buy and "
                "sell rules for this market.",
            "canShow": atPort && ((lease["active"] &&
                function_exists("hasLocalMarket", Port) &&
                Port->hasLocalMarket()) ||
                sizeof(orders) > 0)
        ]);
    }
    Data[to_string(counter++)] = ([
        "name": sprintf("Travel to Another Port from %s", portName),
        "type": "travel",
        "description": atPort ?
            "Send a vehicle from this port to another destination." :
            accessDescription,
        "canShow": atPort
    ]);
    Data[to_string(counter++)] = ([
        "name": sprintf("Hire Crew at %s", portName),
        "type": "hireCrew",
        "description": atPort ?
            "Hire crew members for your vehicles at this port." :
            accessDescription,
        "canShow": atPort
    ]);
    Data[to_string(counter++)] = ([
        "name": "Return to Previous Menu",
        "type": "exit",
        "description": "Return to the main trading menu.",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User && Data[selection]["canShow"])
    {
        string type = Data[selection]["type"];
        ret = (type == "exit");

        if (!ret && !userIsAtPort())
        {
            tell_object(User, portAccessMessage(Port->getPortName()) +
                "\n");
            ret = -1;
        }
        else switch(type)
        {
            case "buy":
            {
                SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/buySelector.c");
                SubselectorObj->setPort(Port);
                break;
            }
            case "sell":
            {
                SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/sellSelector.c");
                SubselectorObj->setPort(Port);
                break;
            }
            case "warehouse":
            {
                SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/warehouseSelector.c");
                SubselectorObj->setPort(Port);
                break;
            }
            case "recurring market orders":
            {
                SubselectorObj = clone_object(
                    "/lib/modules/domains/trading/selectors/"
                    "recurringLocalMarketOrderSelector.c");
                SubselectorObj->setPort(Port);
                break;
            }
            case "travel":
            {
                SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/travelSelector.c");
                SubselectorObj->setPort(Port);
                break;
            }
            case "hireCrew":
            {
                SubselectorObj = clone_object("/lib/modules/domains/workerSelector.c");
                SubselectorObj->setDomain("trading");
                SubselectorObj->setLocation(Port);
                break;
            }
        }

        if (SubselectorObj)
        {
            move_object(SubselectorObj, User);
            SubselectorObj->registerEvent(this_object());
            SubselectorObj->initiateSelector(User);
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
    string displayType = Data[choice]["canShow"] ? "choice enabled" : "choice disabled";
    return sprintf("%s[%s]%s - %s%s",
        (NumColumns < 3) ? "    " : "",
        configuration->decorate("%s", "number", "selector", colorConfiguration),
        padSelectionDisplay(choice),
        configuration->decorate("%-30s", displayType, "selector", colorConfiguration),
        displayDetails(choice));
}
