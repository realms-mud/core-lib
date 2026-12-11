//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object SubselectorObj;
private object TradingService;
private object SelectedPort;
private int justDisplayedStatus = 0;

/////////////////////////////////////////////////////////////////////////////
private void displayTradingStatus()
{
    mapping data = TradingService->getTradingData(User);
    string colorConfig = User->colorConfiguration();
    object commandsService = getService("commands");
    string charset = User->charsetConfiguration();

    string statusDisplay =
        commandsService->buildBanner(colorConfig, charset, "top",
            sprintf("%s Trading Status", data["firm"]));

    // Company information
    statusDisplay += commandsService->banneredContent(colorConfig, charset,
        configuration->decorate("Location: ", "field header", "research", colorConfig) +
        configuration->decorate(data["location"], "field data", "research", colorConfig) +
        configuration->decorate("        Date: ", "field header", "research", colorConfig) +
        configuration->decorate(data["date"], "field data", "research", colorConfig));

    // Financial status
    statusDisplay += commandsService->banneredContent(colorConfig, charset,
        configuration->decorate("Cash: ", "field header", "research", colorConfig) +
        configuration->decorate(sprintf("%d gold", data["cash"]), "field data", "research", colorConfig) +
        configuration->decorate("     Bank: ", "field header", "research", colorConfig) +
        configuration->decorate(sprintf("%d gold", data["bank"]), "field data", "research", colorConfig) +
        configuration->decorate("     Debt: ", "field header", "research", colorConfig) +
        configuration->decorate(sprintf("%d gold", data["debt"]),
            data["debt"] > 0 ? "penalty modifier" : "field data", "research", colorConfig));

    // Vehicle information (updated for multiple vehicles)
    object *vehicles = User->getVehicles();
    if (sizeof(vehicles))
    {
        foreach(object vehicle in vehicles)
        {
            if (objectp(vehicle))
            {
                mapping blueprint = vehicle->getBlueprint();
                statusDisplay += commandsService->banneredContent(colorConfig, charset,
                    configuration->decorate(sprintf("Vehicle: %s", blueprint["type"]), "field header", "research", colorConfig) +
                    configuration->decorate(sprintf("  Location: %s", blueprint["location"]), "field data", "research", colorConfig)
                );
                statusDisplay += commandsService->banneredContent(colorConfig, charset,
                    configuration->decorate("Capacity: ", "field header", "research", colorConfig) +
                    configuration->decorate(sprintf("%d/%d units", vehicle->getUsedSpace(), blueprint["capacity"]),
                        "field data", "research", colorConfig) +
                    configuration->decorate("     Protection: ", "field header", "research", colorConfig) +
                    configuration->decorate(sprintf("%d", blueprint["protection"]), "field data", "research", colorConfig)
                );
            }
        }
    }
    else
    {
        statusDisplay += commandsService->banneredContent(colorConfig, charset,
            configuration->decorate("No vehicles owned.", "penalty modifier", "research", colorConfig));
    }

    statusDisplay += commandsService->buildBanner(colorConfig, charset, "bottom", "-");

    tell_object(User, statusDisplay);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Main Trading Menu";
    Type = "Trading";
    Data = ([]);

    TradingService = getService("trading");
    SelectedPort = 0;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    int counter = 1;
    mapping pendingJourney = getService("travel")->getPendingJourney(User);
    int journeyPending = mappingp(pendingJourney) &&
        sizeof(pendingJourney);

    if (TradingService->isTradingBankrupt(User))
    {
        string colorConfig = User->colorConfiguration();
        object commandsService = getService("commands");
        string charset = User->charsetConfiguration();

        string bankruptDisplay = commandsService->buildBanner(
            colorConfig, charset, "top", "Bankruptcy");
        bankruptDisplay += commandsService->banneredContent(
            colorConfig, charset,
            configuration->decorate(
                "Your trading company has gone bankrupt! You have no "
                "cash, no savings, no vehicles, and outstanding debt.",
                "failure", "selector", colorConfig));
        bankruptDisplay += commandsService->banneredContent(
            colorConfig, charset,
            configuration->decorate(
                sprintf("Final Debt: %d gold",
                    TradingService->getTradingDebt(User)),
                "penalty modifier", "research", colorConfig));
        bankruptDisplay += commandsService->buildBanner(
            colorConfig, charset, "bottom", "-");
        tell_object(User, bankruptDisplay);
    }

    Data[to_string(counter++)] = ([
        "name": "View Company Status",
        "type": "status",
        "description": "Display your trading company's financial status, vehicle information, and current location.",
        "canShow": 1
    ]);
    Data[to_string(counter++)] = ([
        "name": "View Market Prices",
        "type": "prices",
        "description": "View current market prices for all goods at any port.",
        "canShow": 1
    ]);
    Data[to_string(counter++)] = ([
        "name": "Browse Contracts",
        "type": "contracts",
        "description": "View and accept trading contracts.",
        "canShow": !journeyPending
    ]);
    Data[to_string(counter++)] = ([
        "name": "Visit Bank",
        "type": "bank",
        "description": "Deposit, withdraw money, or manage loans.",
        "canShow": !journeyPending
    ]);
    Data[to_string(counter++)] = ([
        "name": "Select Port",
        "type": "selectPort",
        "description": "Choose a port to manage trading actions at that location.",
        "canShow": !journeyPending
    ]);
    Data[to_string(counter++)] = ([
        "name": "Manage Vehicles",
        "type": "vehicles",
        "description": "Purchase, upgrade, and manage your trading vehicles.",
        "canShow": !journeyPending
    ]);

    if (journeyPending)
    {
        Data[to_string(counter++)] = ([
            "name": "Resume Pending Journey",
            "type": "resume journey",
            "description": sprintf("Continue your saved journey to %s.",
                capitalize(pendingJourney["destination"])),
            "canShow": 1
        ]);
    }

    if (TradingService->canRetireFromTrading(User))
    {
        Data[to_string(counter++)] = ([
            "name": sprintf("Retire (%s)",
                TradingService->getTradingRetirementRating(User)),
            "type": "retire",
            "description": sprintf("End your trading career. Net worth: %d gold. "
                "Rating: %s.",
                TradingService->getTradingNetWorth(User),
                TradingService->getTradingRetirementRating(User)),
            "canShow": !journeyPending
        ]);
    }

    Data[to_string(counter++)] = ([
        "name": "Exit Trading Menu",
        "type": "exit",
        "description": "Close the trading interface.",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User)
    {
        string selectionType = Data[selection]["type"];
        ret = (selectionType == "exit");

        if (!ret && Data[selection]["canShow"])
        {
            switch(selectionType)
            {
                case "status":
                {
                    displayTradingStatus();
                    justDisplayedStatus = 1;
                    ret = -1;
                    break;
                }
                case "prices":
                {
                    SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/marketPricesSelector.c");
                    break;
                }
                case "contracts":
                {
                    SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/contractsSelector.c");
                    break;
                }
                case "bank":
                {
                    SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/bankSelector.c");
                    break;
                }
                case "selectPort":
                {
                    SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/selectPortSelector.c");
                    break;
                }
                case "vehicles":
                {
                    SubselectorObj = clone_object("/lib/modules/domains/trading/selectors/vehicleSelector.c");
                    SubselectorObj->setLocation(User->getCurrentLocation());
                    break;
                }
                case "resume journey":
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/trading/selectors/"
                        "travelConfirmSelector.c");
                    SubselectorObj->setPendingJourney(
                        getService("travel")->getPendingJourney(User));
                    break;
                }
                case "retire":
                {
                    string colorConfig = User->colorConfiguration();
                    object commandsService = getService("commands");
                    string charset = User->charsetConfiguration();

                    string retireDisplay = commandsService->buildBanner(
                        colorConfig, charset, "top", "Retirement");
                    retireDisplay += commandsService->banneredContent(
                        colorConfig, charset,
                        configuration->decorate(
                            sprintf("Congratulations, %s!",
                                User->getFirmName()),
                            "success", "quests", colorConfig));
                    retireDisplay += commandsService->banneredContent(
                        colorConfig, charset,
                        configuration->decorate(
                            sprintf("Net Worth: %d gold",
                                TradingService->getTradingNetWorth(User)),
                            "field data", "research", colorConfig));
                    retireDisplay += commandsService->banneredContent(
                        colorConfig, charset,
                        configuration->decorate(
                            sprintf("Final Rating: %s",
                                TradingService->getTradingRetirementRating(
                                    User)),
                            "field header", "research", colorConfig));
                    retireDisplay += commandsService->buildBanner(
                        colorConfig, charset, "bottom", "-");

                    tell_object(User, retireDisplay);
                    ret = 1;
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
    int ret = objectp(SubselectorObj) || justDisplayedStatus;
    if (justDisplayedStatus)
    {
        justDisplayedStatus = 0;
    }
    return ret;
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
