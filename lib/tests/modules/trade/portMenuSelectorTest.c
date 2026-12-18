//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object PortMenuSelector;
object MockPort;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "resetPlayerMessages",
        "navigateToPortMenuSelector",
        "findMenuOption"
    });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("testtrader");
    Player->colorConfiguration("none");
    Player->addCommands();
    Player->initializeTrader();
    Player->setCurrentLocation("Port Alpha");

    MockPort = clone_object("/lib/tests/support/environment/mockTradePort.c");
    MockPort->setPortName("Port Alpha");
    MockPort->setShortDescription("A bustling port city.");
    getService("trading")->registerPort(MockPort);
    Player->addVehicle("wagon", "Port Alpha");

    if (objectp(PortMenuSelector)) destruct(PortMenuSelector);
    PortMenuSelector = clone_object("/lib/modules/domains/trading/selectors/portMenuSelector.c");
    move_object(PortMenuSelector, Player);
    PortMenuSelector->setPort(MockPort);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(PortMenuSelector);
    destruct(Player);
    destruct(MockPort);
}

/////////////////////////////////////////////////////////////////////////////
private void resetPlayerMessages()
{
    if (Player && function_exists("resetCatchList", Player))
    {
        Player->resetCatchList();
    }
}

/////////////////////////////////////////////////////////////////////////////
private void navigateToPortMenuSelector()
{
    resetPlayerMessages();
    PortMenuSelector->initiateSelector(Player);
}

/////////////////////////////////////////////////////////////////////////////
private string findMenuOption(string optionText)
{
    string message = Player->caughtMessage();
    string *lines = explode(message, "\n");
    string ret = "0";

    foreach (string line in lines)
    {
        // Remove ANSI codes
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);

        if (sizeof(regexp(({ line }), optionText, 1)))
        {
            ret = regreplace(line, "^.*[[]([0-9]+)[^-]+- " + optionText + ".*", "\\1", 1);
            break;
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void PortMenuSelectorDisplaysMenu()
{
    navigateToPortMenuSelector();
    string message = Player->caughtMessage();

    ExpectSubStringMatch("Port Menu", message);
    ExpectSubStringMatch("Buy Goods at Port Alpha", message);
    ExpectSubStringMatch("Sell Goods at Port Alpha", message);
    ExpectSubStringMatch("Manage Warehouse at Port Alpha", message);
    ExpectSubStringMatch("Travel to Another Port from Port Alpha", message);
    ExpectSubStringMatch("Hire Crew at Port Alpha", message);
    ExpectSubStringMatch("Return to Previous Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void RemotePortServicesAreDisabled()
{
    Player->setCurrentLocation("Port Beta");
    navigateToPortMenuSelector();
    string message = Player->caughtMessage();

    ExpectSubStringMatch("Travel to Port Alpha before using its services",
        message);
    ExpectSubStringMatch("Buy Goods at Port Alpha", message);
    ExpectSubStringMatch("Sell Goods at Port Alpha", message);
    ExpectSubStringMatch("Manage Warehouse at Port Alpha", message);
    ExpectSubStringMatch("Hire Crew at Port Alpha", message);

    string buyOption = findMenuOption("Buy Goods at Port Alpha");
    command(buyOption, Player);
    ExpectFalse(sizeof(regexp(({ Player->caughtMessage() }),
        "Spices")) > 0);
}

/////////////////////////////////////////////////////////////////////////////
void PortServiceRechecksLocationWhenSelected()
{
    navigateToPortMenuSelector();
    string buyOption = findMenuOption("Buy Goods at Port Alpha");
    Player->setCurrentLocation("Port Beta");
    resetPlayerMessages();

    command(buyOption, Player);
    string message = implode(Player->caughtMessages(), "\n");

    ExpectSubStringMatch("You must be at Port Alpha to use its services",
        message);
    ExpectFalse(sizeof(regexp(({ message }), "Spices")) > 0);
}

/////////////////////////////////////////////////////////////////////////////
void ConfiguredMarketExposesLeasedWarehouseRecurringOrderControls()
{
    destruct(MockPort);
    MockPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MockPort->setPortName("Port Alpha");
    MockPort->configureLocalMarketItemWithBudget(
        "/lib/instances/items/materials/wood/oak.c", 1.0, 5, 10, 0,
        1000000);
    Player->setWarehouseState("Port Alpha", ([
        "capacity": 100,
        "inventory": ([]),
        "rent paid": time() + 3600
    ]));
    Player->succeedTradingStatePersistenceForTest(1);
    PortMenuSelector->setPort(MockPort);
    mapping orderResult = getService("trading")->
        createRecurringLocalMarketOrder(Player, MockPort, ([
            "action": "buy",
            "commodity": "/lib/instances/items/materials/wood/oak.c",
            "quantity": 1,
            "cadence": 3600,
            "unit price limit": 1000,
            "total spend cap": 10000,
            "reserve stock": 0,
            "partial policy": "all-or-nothing"
        ]));
    ExpectTrue(orderResult["success"]);

    navigateToPortMenuSelector();
    string orderOption = findMenuOption(
        "Recurring Local-Market Orders at Port Alpha");
    ExpectTrue(orderOption != "0",
        "A configured market and active lease should expose order controls");
    command(orderOption, Player);
    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Create a recurring market order", message);
    ExpectSubStringMatch("no vehicles are sourced", message);
    command("describe 2", Player);
    message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Next attempt in", message);
    ExpectSubStringMatch("Last result:", message);
}

/////////////////////////////////////////////////////////////////////////////
void RecurringOrderWizardSavesExplicitBuyPolicyAndBounds()
{
    destruct(MockPort);
    MockPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MockPort->setPortName("Port Alpha");
    MockPort->configureLocalMarketItemWithBudget(
        "/lib/instances/items/materials/wood/oak.c", 1.0, 5, 10, 0,
        1000000);
    Player->setWarehouseState("Port Alpha", ([
        "capacity": 100,
        "inventory": ([]),
        "rent paid": time() + 3600
    ]));
    Player->succeedTradingStatePersistenceForTest(1);
    PortMenuSelector->setPort(MockPort);
    navigateToPortMenuSelector();
    string orderOption = findMenuOption(
        "Recurring Local-Market Orders at Port Alpha");
    ExpectTrue(orderOption != "0",
        "A configured market and active lease should expose order controls");
    command(orderOption, Player);
    ExpectSubStringMatch("Create a recurring market order",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("Choose which explicit action",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("Choose a commodity explicitly traded",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("Choose the maximum quantity",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("Choose the recurring execution cadence",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("Choose exactly how stock",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("Set the maximum marginal unit price",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("Set the cumulative maximum gold",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("Review this recurring buy order",
        Player->caughtMessage());
    command("1", Player);
    ExpectSubStringMatch("is active at Port Alpha",
        implode(Player->caughtMessages(), "\n"));

    mapping orders = Player->getRecurringLocalMarketOrders();
    ExpectEq(1, sizeof(orders));
    string orderId = m_indices(orders)[0];
    mapping order = orders[orderId];
    ExpectEq("buy", order["action"]);
    ExpectEq("/lib/instances/items/materials/wood/oak.c",
        order["commodity"]);
    ExpectEq(1, order["quantity"]);
    ExpectEq(3600, order["cadence"]);
    ExpectEq("all-or-nothing", order["partial policy"]);
    ExpectTrue(order["unit price limit"] > 0);
    ExpectTrue(order["total spend cap"] > 0);
    ExpectEq("active", order["status"]);
}

/////////////////////////////////////////////////////////////////////////////
void PortMenuSelectorHandlesBuySelection()
{
    navigateToPortMenuSelector();
    string buyOption = findMenuOption("Buy Goods at Port Alpha");
    command(buyOption, Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Spices", message);
    ExpectSubStringMatch("Return to Previous Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void PortMenuSelectorHandlesSellSelection()
{
    navigateToPortMenuSelector();
    string sellOption = findMenuOption("Sell Goods at Port Alpha");
    command(sellOption, Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("from 1 to 1", message);
    ExpectSubStringMatch("Return to Previous Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void PortMenuSelectorHandlesWarehouseSelection()
{
    navigateToPortMenuSelector();
    string warehouseOption = findMenuOption("Manage Warehouse at Port Alpha");
    command(warehouseOption, Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Warehouse", message);
    ExpectSubStringMatch("Return to Previous Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void PortMenuSelectorHandlesTravelSelection()
{
    navigateToPortMenuSelector();
    string travelOption = findMenuOption("Travel to Another Port from Port Alpha");
    command(travelOption, Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Travel", message);
    ExpectSubStringMatch("Return to Previous Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void PortMenuSelectorHandlesHireCrewSelection()
{
    navigateToPortMenuSelector();
    string hireCrewOption = findMenuOption("Hire Crew at Port Alpha");
    command(hireCrewOption, Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Hire Crew", message);
    ExpectSubStringMatch("Return to Previous Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void PortMenuSelectorHandlesReturnToPreviousMenu()
{
    object ParentSelector = 
        clone_object("/lib/modules/domains/trading/selectors/selectPortSelector.c");
    move_object(ParentSelector, Player);
    ParentSelector->initiateSelector(Player);

    string alphaOption = findMenuOption("Port Alpha");
    resetPlayerMessages();
    command(alphaOption, Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Buy Goods at Port Alpha", message);

    string returnOption = findMenuOption("Return to Previous Menu");
    resetPlayerMessages();
    command(returnOption, Player);

    message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Select Port", message);
    ExpectSubStringMatch("Port Alpha", message);
    ExpectSubStringMatch("Return to Previous Menu", message);
    destruct(ParentSelector);
}

/////////////////////////////////////////////////////////////////////////////
void PortMenuSelectorHandlesInvalidInput()
{
    navigateToPortMenuSelector();
    resetPlayerMessages();
    command("999", Player);
    string message = Player->caughtMessage();
    ExpectSubStringMatch("Port Menu", message);
    ExpectSubStringMatch("Buy Goods at Port Alpha", message);
}
