//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object SubselectorObj;
private object TradingService;
private string PendingVehicleContract;
private string PendingVehicleRouteType;

///////////////////////////////////////////////////////////////////////////////
private string routeTypeForContract(mapping contract)
{
    string ret = 0;
    if (mappingp(contract) && stringp(contract["source port"]) &&
        stringp(contract["destination"]))
    {
        foreach (object port in TradingService->getAvailablePorts())
        {
            if (objectp(port) && function_exists("getPortName", port) &&
                function_exists("getTradeRoutes", port) &&
                lower_case(port->getPortName()) ==
                    lower_case(contract["source port"]))
            {
                mapping routes = port->getTradeRoutes();
                if (mappingp(routes))
                {
                    foreach (string destination, mapping route in routes)
                    {
                        if (lower_case(destination) ==
                                lower_case(contract["destination"]) &&
                            mappingp(route) && stringp(route["type"]))
                        {
                            ret = route["type"];
                        }
                    }
                }
            }
        }
    }
    return ret;
}

///////////////////////////////////////////////////////////////////////////////
private void assignSelectedVehicle(string contractId, string routeType,
    object vehicle)
{
    mapping activeContracts = User->getActiveContracts();
    int assigned = 0;
    int attempted = 0;
    if (mappingp(activeContracts) && member(activeContracts, contractId) &&
        !objectp(User->getVehicleForTradeRun(contractId)) &&
        objectp(vehicle) && member(User->getVehicles(), vehicle) > -1)
    {
        mapping blueprint = vehicle->getBlueprint();
        if (mappingp(blueprint) && blueprint["route type"] == routeType &&
            User->assignVehicleToTradeRun(contractId, vehicle))
        {
            attempted = 1;
            if (User->persistTradingState())
            {
                assigned = 1;
                tell_object(User, getService("configuration")->decorate(
                    sprintf("%s is assigned to the contract.",
                        blueprint["display name"]),
                    "success", "selector", User->colorConfiguration()));
            }
            else
            {
                User->unassignVehicleFromTradeRun(contractId);
                tell_object(User, "The vehicle assignment could not be saved "
                    "and was reverted.\n");
            }
        }
    }
    if (!assigned && !attempted && objectp(vehicle))
    {
        tell_object(User, "The contract or vehicle is no longer available "
            "for assignment.\n");
    }
}

///////////////////////////////////////////////////////////////////////////////
private string padAndDecorate(string text, int width, string deco, string section, string color)
{
    // Pad the raw text to the desired width, then decorate
    int pad = width - textWidth(text);
    string padded = text + ((pad > 0) ? sprintf("%*s", pad, "") : "");
    return configuration->decorate(padded, deco, section, color);
}

///////////////////////////////////////////////////////////////////////////////
private string padRowToBanner(string row, int bannerWidth)
{
    int pad = bannerWidth - textWidth(row);

    return row + ((pad > 0) ? sprintf("%*s", pad, "") : "");
}

///////////////////////////////////////////////////////////////////////////////
private int contractCargoReadiness(string contractId, mapping contract)
{
    int ret = 0;
    int quantity = to_int(contract["quantity"]);
    int outstanding = quantity - to_int(contract["delivered"]);
    object vehicle = function_exists("getVehicleForTradeRun", User) ?
        User->getVehicleForTradeRun(contractId) : 0;
    string itemType = contract["item type"];

    if (outstanding < 0)
    {
        outstanding = 0;
    }

    if (outstanding > 0 && objectp(vehicle) &&
        function_exists("getCargoQuantity", vehicle) &&
        stringp(itemType))
    {
        string *blueprints = TradingService->getItemListForType(itemType);
        if (pointerp(blueprints))
        {
            foreach (string blueprint in blueprints)
            {
                ret += vehicle->getCargoQuantity(blueprint);
            }
        }
        if (ret > outstanding)
        {
            ret = outstanding;
        }
    }
    return ret;
}

///////////////////////////////////////////////////////////////////////////////
private void displayActiveContracts()
{
    mapping activeContracts = User->getActiveContracts();
    string colorConfiguration = User->colorConfiguration();
    object configuration = getService("configuration");
    object commandsService = getService("commands");
    string charset = User->charsetConfiguration();

    int bannerWidth = 75;
    string contractDisplay = commandsService->buildBanner(colorConfiguration, charset, "top",
        "Active Trading Contracts");

    if (!sizeof(activeContracts))
    {
        string line = configuration->decorate(
            "You have no active contracts.", "note", "selector", colorConfiguration);
        contractDisplay += commandsService->banneredContent(
            colorConfiguration, charset, padRowToBanner(line, bannerWidth));
    }
    else
    {
        string *contractIds = m_indices(activeContracts);
        foreach(string id in contractIds)
        {
            mapping contract = activeContracts[id];

            int minutesLeft = TradingService->getMinutesUntilDeadline(contract["deadline"]);
            string timeLeftDisplay = TradingService->formatTimeLeft(minutesLeft);

            // Determine urgency color and label
            string urgencyColor = "field data";
            string urgencyLabel = "";
            if (minutesLeft > 0)
            {
                if (minutesLeft <= 3 * 1440)
                {
                    urgencyColor = "failure";
                    urgencyLabel = " [URGENT]";
                }
                else if (minutesLeft <= 7 * 1440)
                {
                    urgencyColor = "warning";
                    urgencyLabel = " [Soon]";
                }
            }
            else
            {
                timeLeftDisplay = "expired";
            }

            string contractLine = configuration->decorate(
                sprintf("  %s: %s", id, contract["description"]),
                "field header", "selector", colorConfiguration);
            contractDisplay += commandsService->banneredContent(
                colorConfiguration, charset, padRowToBanner(contractLine, bannerWidth));

            string sourcePort = stringp(contract["source port"]) ?
                contract["source port"] : "Unknown";
            string sourceLine = sprintf("    Source: %s", sourcePort);
            sourceLine = configuration->decorate(sourceLine, "field data",
                "selector", colorConfiguration);
            contractDisplay += commandsService->banneredContent(
                colorConfiguration, charset,
                padRowToBanner(sourceLine, bannerWidth));

            // Decorate only the time left with urgency color, and append urgency label
            string statusLine = sprintf("    Destination: %s     Time Left: %s%s",
                contract["destination"],
                configuration->decorate(timeLeftDisplay, urgencyColor, "selector", colorConfiguration),
                configuration->decorate(urgencyLabel, "selected", "selector", colorConfiguration));
            statusLine = configuration->decorate(statusLine, "field data", "selector", colorConfiguration);

            contractDisplay += commandsService->banneredContent(
                colorConfiguration, charset, padRowToBanner(statusLine, bannerWidth));

            int progress = TradingService->calculateContractProgress(User, contract);
            string progressLine = configuration->decorate(
                sprintf("    Progress: %d%% complete", progress),
                progress >= 100 ? "bonus modifier" : "field data", "selector", colorConfiguration);
            contractDisplay += commandsService->banneredContent(
                colorConfiguration, charset, padRowToBanner(progressLine, bannerWidth));

            int delivered = to_int(contract["delivered"]);
            int quantity = to_int(contract["quantity"]);
            int remaining = quantity - delivered;
            if (remaining < 0)
            {
                remaining = 0;
            }
            string readinessLine = configuration->decorate(
                sprintf("    Delivered: %d of %d     Cargo ready: %d of %d "
                    "remaining",
                    delivered, quantity,
                    contractCargoReadiness(id, contract), remaining),
                "field data", "selector", colorConfiguration);
            contractDisplay += commandsService->banneredContent(
                colorConfiguration, charset,
                padRowToBanner(readinessLine, bannerWidth));
        }
    }

    contractDisplay += commandsService->buildBanner(colorConfiguration, charset, "bottom", "-");
    tell_object(User, contractDisplay);
}

///////////////////////////////////////////////////////////////////////////////
private void displayContractOffer(mapping contractData)
{
    object configuration = getService("configuration");
    string details = sprintf(
        "Contract: %s\nSource: %s\nDestination: %s\n"
        "Cargo: %d units of %s\nReward: %d gold\nTime remaining: %s\n",
        contractData["description"], contractData["source port"],
        contractData["destination"], to_int(contractData["quantity"]),
        contractData["item type"], to_int(contractData["reward"]),
        TradingService->formatTimeLeft(contractData["minutes left"]));

    tell_object(User, configuration->decorate(details, "field data",
        "selector", User->colorConfiguration()));
}

///////////////////////////////////////////////////////////////////////////////
private void acceptContract(mapping contractData)
{
    object configuration = getService("configuration");
    string contractId = contractData["contract id"];
    string portName = contractData["source port"];

    int accepted = TradingService->acceptContract(User, portName, contractId);

    if (accepted)
    {
        tell_object(User, configuration->decorate(
            sprintf("You have accepted the contract '%s' to %s.", 
                contractData["description"], 
                portName),
            "success", "selector", User->colorConfiguration()));
    }
    else
    {
        tell_object(User, configuration->decorate(
            "Failed to accept the contract.", "failure", "selector", User->colorConfiguration()));
    }
}

///////////////////////////////////////////////////////////////////////////////
private void declineContract(mapping contractData)
{
    object configuration = getService("configuration");
    int declined = TradingService->declineContract(User,
        contractData["source port"], contractData["contract id"]);

    if (declined)
    {
        tell_object(User, configuration->decorate(
            sprintf("You declined the contract '%s'.",
                contractData["description"]),
            "success", "selector", User->colorConfiguration()));
    }
    else
    {
        tell_object(User, configuration->decorate(
            "That contract offer is no longer available to decline.",
            "failure", "selector", User->colorConfiguration()));
    }
}

///////////////////////////////////////////////////////////////////////////////
private void abandonContract(string contractId)
{
    object configuration = getService("configuration");
    mapping contracts = User->getActiveContracts();
    mapping contract = ([]);
    string description = "contract";
    object vehicle = 0;
    if (mappingp(contracts) && member(contracts, contractId) &&
        mappingp(contracts[contractId]) &&
        stringp(contracts[contractId]["description"]))
    {
        contract = contracts[contractId] + ([]);
        description = contract["description"];
        vehicle = User->getVehicleForTradeRun(contractId);
    }

    if (TradingService->abandonContract(User, contractId))
    {
        if (User->persistTradingState())
        {
            tell_object(User, configuration->decorate(
                sprintf("You abandoned the contract '%s'. Any cargo remains "
                    "with its vehicle.", description),
                "success", "selector", User->colorConfiguration()));
        }
        else
        {
            if (TradingService->restoreAbandonedContract(User, contractId,
                contract, vehicle))
            {
                tell_object(User, sprintf("The contract '%s' could not be "
                    "saved, so it and its vehicle assignment were restored. "
                    "Your cargo was not changed.\n", description));
            }
            else
            {
                tell_object(User, sprintf("The contract '%s' could not be "
                    "saved or restored. Stay connected and contact an "
                    "administrator before retrying.\n", description));
            }
        }
    }
    else
    {
        tell_object(User, configuration->decorate(
            "This contract cannot be abandoned. Contracts with completed "
            "deliveries must remain active so their progress is preserved.",
            "failure", "selector", User->colorConfiguration()));
    }
}

///////////////////////////////////////////////////////////////////////////////
private void deliverContract(string contractId)
{
    object configuration = getService("configuration");
    mapping contracts = User->getActiveContracts();
    int delivered = 0;
    mapping contract = ([]);

    if (mappingp(contracts) && member(contracts, contractId) &&
        mappingp(contracts[contractId]) &&
        function_exists("getCurrentLocation", User))
    {
        contract = contracts[contractId] + ([]);
        string destination = contracts[contractId]["destination"];
        string location = User->getCurrentLocation();

        if (stringp(destination) && stringp(location) &&
            lower_case(destination) == lower_case(location))
        {
            delivered = TradingService->deliverContractAtDestination(
                User, contractId, location);
        }
    }

    if (delivered > 0)
    {
        contracts = User->getActiveContracts();
        if (member(contracts, contractId) &&
            mappingp(contracts[contractId]))
        {
            contract = contracts[contractId] + ([]);
            int progress =
                TradingService->calculateContractProgress(User, contract);
            tell_object(User, configuration->decorate(
                sprintf("You deliver %d units. Contract progress: %d%%.",
                    delivered, progress),
                "success", "selector", User->colorConfiguration()) + "\n");
        }
        else
        {
            tell_object(User, configuration->decorate(
                sprintf("Contract '%s' completed! You earned %d gold.",
                    contract["description"], to_int(contract["reward"])),
                "success", "quests", User->colorConfiguration()) + "\n");
            catch(User->notifyCustomEvent("onContractCompleted"); nolog);
        }
    }
    else if (!delivered)
    {
        tell_object(User, configuration->decorate(
            "No eligible contract cargo could be delivered here. Check "
            "that the assigned vehicle and goods are at this destination.",
            "failure", "selector", User->colorConfiguration()) + "\n");
    }
}

///////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 1;
    AllowAbort = 1;
    Description = "Trading Contracts";
    Type = "Contracts";
    Data = ([]);
    TradingService = getService("trading");
}

///////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object configuration = getService("configuration");
    mapping contracts = TradingService->queryAvailableContracts(User);
    mapping activeContracts = User->getActiveContracts();

    Data = ([]);
    int counter = 1;

    if (sizeof(activeContracts))
    {
        Data[to_string(counter++)] = ([
            "name":sprintf("View Active Contracts (%d)", sizeof(activeContracts)),
            "type" : "active",
            "description" : "Review your currently accepted contracts and their status.",
            "canShow" : 1
        ]);

        string location = function_exists("getCurrentLocation", User) ?
            User->getCurrentLocation() : 0;
        foreach (string id, mapping contract in activeContracts)
        {
            int delivered = to_int(contract["delivered"]);
            string description = contract["description"];
            if (!stringp(description))
            {
                description = id;
            }
            Data[to_string(counter++)] = ([
                "name": sprintf("Abandon %s", description),
                "type": "abandon",
                "contract id": id,
                "description": delivered > 0 ?
                    "This contract has completed deliveries. It cannot "
                        "be abandoned because the contract record must "
                        "preserve that progress." :
                    sprintf("Abandon %s. Any cargo in its assigned "
                        "vehicle remains untouched.", description),
                "canShow": delivered == 0
            ]);

            object vehicle = User->getVehicleForTradeRun(id);
            string routeType = routeTypeForContract(contract);
            if (!objectp(vehicle) && stringp(routeType) &&
                sizeof(routeType))
            {
                Data[to_string(counter++)] = ([
                    "name": sprintf("Assign vehicle: %s", description),
                    "type": "assign vehicle",
                    "contract id": id,
                    "route type": routeType,
                    "description": sprintf("Choose a %s vehicle for this "
                        "contract's fixed route.", routeType),
                    "canShow": 1
                ]);
            }
            if (stringp(location) && sizeof(location) &&
                stringp(contract["destination"]) &&
                lower_case(contract["destination"]) ==
                    lower_case(location) &&
                objectp(vehicle) &&
                function_exists("getLocation", vehicle) &&
                lower_case(vehicle->getLocation()) ==
                    lower_case(location))
            {
                Data[to_string(counter++)] = ([
                    "name": sprintf("Deliver %s", description),
                    "type": "deliver",
                    "contract id": id,
                    "description": sprintf("Deliver available cargo "
                        "for %s at %s.", description, location),
                    "canShow": 1
                ]);
            }
        }
    }

    if (!mappingp(contracts) || !sizeof(contracts))
    {
        Data[to_string(counter++)] = ([
            "name": "No Contracts Available",
            "type" : "empty",
            "description" : "There are no contracts available currently.",
            "canShow" : 0
        ]);
    }
    else
    {
        string* contractIds = m_indices(contracts);
        foreach(string id in contractIds)
        {
            mapping contract = contracts[id];

            int minutesLeft = TradingService->getMinutesUntilDeadline(contract["deadline"]);
            string timeLeftDisplay = TradingService->formatTimeLeft(minutesLeft);

            if (minutesLeft > 0)
            {
                string urgency = "";
                if (minutesLeft <= 3 * 1440)
                    urgency = " [URGENT]";
                else if (minutesLeft <= 7 * 1440)
                    urgency = " [Soon]";

                Data[to_string(counter++)] = ([
                    "name": sprintf("Review: %s%s",
                        contract["description"], urgency),
                    "type": "review",
                    "contract data": contract,
                    "source port": contract["source port"],
                    "description": sprintf("Review the fixed route and "
                        "terms for this offer from %s to %s.",
                        contract["source port"], contract["destination"]),
                    "canShow": 1
                ]);
                Data[to_string(counter++)] = ([
                    "name": sprintf("Accept: %s%s",
                        contract["description"], urgency),
                    "type": "available",
                    "contract id" : id,
                    "contract data" : contract,
                    "source port" : contract["source port"],
                    "destination" : contract["destination"],
                    "minutes left" : minutesLeft,
                    "description" : sprintf("Contract: %s\n"
                        "Source: %s\n"
                        "Destination: %s\n"
                        "Reward: %d gold\n"
                        "Time Remaining: %s\n"
                        "Item Type: %s (Quantity: %d)",
                        contract["description"],
                        contract["source port"],
                        contract["destination"],
                        contract["reward"],
                        timeLeftDisplay,
                        contract["item type"],
                        contract["quantity"]),
                    "canShow": 1
                ]);
                Data[to_string(counter++)] = ([
                    "name": sprintf("Decline: %s",
                        contract["description"]),
                    "type": "decline",
                    "contract id": id,
                    "contract data": contract,
                    "source port": contract["source port"],
                    "description": sprintf("Decline the offer '%s' from "
                        "%s. It will no longer appear for you on this "
                        "port's current contract board.",
                        contract["description"], contract["source port"]),
                    "canShow": 1
                ]);
            }
        }
    }

    Data[to_string(counter++)] = ([
        "name": "Return to Trading Menu",
        "type" : "exit",
        "description" : "Return to the main trading menu.",
        "canShow" : 1
    ]);
}

///////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int result = -1;
    if (User && Data[selection]["canShow"])
    {
        string type = Data[selection]["type"];
        switch (type)
        {
        case "active":
            displayActiveContracts();
            result = -1;
            break;
        case "deliver":
        {
            string contractId = Data[selection]["contract id"];
            deliverContract(contractId);
            mapping activeContracts = User->getActiveContracts();
            if (!member(activeContracts, contractId))
            {
                Data[selection]["canShow"] = 0;
            }
            result = -1;
            break;
        }
        case "review":
        {
            displayContractOffer(Data[selection]["contract data"]);
            result = -1;
            break;
        }
        case "available":
        {
            acceptContract(Data[selection]);
            result = -1;
            break;
        }
        case "decline":
        {
            mapping contractData = Data[selection]["contract data"] + ([]);
            contractData["contract id"] = Data[selection]["contract id"];
            contractData["source port"] = Data[selection]["source port"];
            declineContract(contractData);
            if (!member(TradingService->queryAvailableContracts(User),
                Data[selection]["contract id"]))
            {
                Data[selection]["canShow"] = 0;
            }
            result = -1;
            break;
        }
        case "abandon":
        {
            string contractId = Data[selection]["contract id"];
            abandonContract(contractId);
            if (!member(User->getActiveContracts(), contractId))
            {
                Data[selection]["canShow"] = 0;
            }
            result = -1;
            break;
        }
        case "assign vehicle":
        {
            PendingVehicleContract = Data[selection]["contract id"];
            PendingVehicleRouteType = Data[selection]["route type"];
            SubselectorObj = clone_object(
                "/lib/modules/domains/trading/selectors/"
                "selectVehicleSelector.c");
            SubselectorObj->setRouteType(PendingVehicleRouteType);
            move_object(SubselectorObj, User);
            SubselectorObj->registerEvent(this_object());
            SubselectorObj->initiateSelector(User);
            result = -1;
            break;
        }
        case "exit":
            notifySynchronous("onSelectorCompleted");
            result = 1;
            break;
        }
    }
    return result;
}

///////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    if (objectp(caller) && caller == SubselectorObj)
    {
        object vehicle = caller->getSelectedVehicle();
        if (objectp(vehicle))
        {
            assignSelectedVehicle(PendingVehicleContract,
                PendingVehicleRouteType, vehicle);
        }
        caller->cleanUp();
        SubselectorObj = 0;
        PendingVehicleContract = 0;
        PendingVehicleRouteType = 0;
        if (User)
        {
            setUpUserForSelection();
            tell_object(User, displayMessage());
        }
    }
    else
    {
        cleanUp();
    }
}

///////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorAborted(object caller)
{
    if (objectp(caller) && caller == SubselectorObj)
    {
        caller->cleanUp();
        SubselectorObj = 0;
        PendingVehicleContract = 0;
        PendingVehicleRouteType = 0;
        if (User)
        {
            setUpUserForSelection();
            tell_object(User, displayMessage());
        }
    }
    else if (objectp(caller))
    {
        caller->cleanUp();
    }
}

///////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay()
{
    return objectp(SubselectorObj);
}

///////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice)
{
    object configuration = getService("configuration");
    string displayType = Data[choice]["canShow"] ? "choice enabled" : "choice disabled";
    string colorConfiguration = User->colorConfiguration();

    string urgencyIndicator = "";
    if (Data[choice]["type"] == "available" && member(Data[choice], "minutes left"))
    {
        if (Data[choice]["minutes left"] <= 3 * 1440)
        {
            urgencyIndicator = configuration->decorate(" [!]", "penalty modifier",
                "research", colorConfiguration);
        }
    }

    return sprintf("%s[%s]%s - %s%s%s",
        (NumColumns < 3) ? "    " : "",
        configuration->decorate("%s", "number", "selector", colorConfiguration),
        padSelectionDisplay(choice),
        configuration->decorate("%-40s", displayType, "selector", colorConfiguration),
        urgencyIndicator,
        displayDetails(choice));
}
