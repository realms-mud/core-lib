//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object ContractsSelector;
object Port;
object DestinationPort;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "resetPlayerMessages",
        "getMenuOptionNumber",
        "addContract",
        "clearContracts",
        "prepareAssignableContract"
    });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    ContractsSelector = clone_object("/lib/modules/domains/trading/selectors/contractsSelector.c");
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("testtrader");
    Player->addCommands();
    Player->initializeTrader();
    Port = clone_object("/lib/modules/domains/trading/tradingPort.c");
    Port.setPortName("Port Alpha");
    getService("trading")->registerPort(Port);

    move_object(Player, Port);
    move_object(ContractsSelector, Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(ContractsSelector)) destruct(ContractsSelector);
    if (objectp(Player)) destruct(Player);
    if (objectp(Port)) destruct(Port);
    if (objectp(DestinationPort)) destruct(DestinationPort);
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
private string getMenuOptionNumber(string optionText)
{
    string ret = "0";
    string message = Player->caughtMessage();
    string *lines = explode(message, "\n");
    foreach (string line in lines)
    {
        // Remove ANSI codes for matching
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
        if (sizeof(regexp(({ line }), optionText)))
        {
            ret = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
            break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void addContract(string id, mapping contract)
{
    Port.addContract(id, contract);
    getService("trading")->registerPort(Port);
}

/////////////////////////////////////////////////////////////////////////////
private void clearContracts()
{
    object *ports = getService("trading")->getAvailablePorts();
    foreach(object port in ports)
    {
        port.clearContracts();
    }
}

/////////////////////////////////////////////////////////////////////////////
void ContractsSelectorMenuDisplaysAnywhere()
{
    object MockEnvironment = clone_object("/lib/tests/support/environment/mockTradeEnvironment.c");
    move_object(Player, MockEnvironment);

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Trading Contracts", message);
    ExpectSubStringMatch("Deliver [0-9]+ units of [A-Za-z ]+ to [A-Za-z]+", message);
    ExpectSubStringMatch("Return to Trading Menu", message);

    move_object(Player, Port);
    destruct(MockEnvironment);
}

/////////////////////////////////////////////////////////////////////////////
void AvailableContractsAreListed()
{
    clearContracts();

    addContract("A1", ([
        "description": "Deliver Iron Ore",
        "destination": "Eledhel",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 10
    ]));
    addContract("A2", ([
        "description": "Deliver Copper",
        "destination": "Eledhel",
        "deadline": getService("trading")->generateDeadline(20000),
        "reward": 80,
        "item type": "metal",
        "quantity": 5
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Deliver Iron Ore", message);
    ExpectSubStringMatch("Deliver Copper", message);
}

/////////////////////////////////////////////////////////////////////////////
void NoAvailableContractsShowsMessage()
{
    clearContracts();

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("No Contracts Available", message);
    ExpectSubStringMatch("Return to Trading Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void ActiveContractsAreListed()
{
    Player->acceptContract("A1", ([
        "description": "Deliver Iron Ore",
        "destination": "Port Alpha",
        "deadline": getService("trading")->generateDeadline(1000),
        "item type": "metal",
        "quantity": 10
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("View Active Contracts", message);
}

/////////////////////////////////////////////////////////////////////////////
void SelectingActiveContractsDisplaysStatus()
{
    Player.colorConfiguration("none");
    Player.charsetConfiguration("ascii");

    Player->acceptContract("A1", ([
        "description": "Deliver Iron Ore",
        "destination": "Port Alpha",
        "deadline": ([ "year": 1, "day": 1, "minute": 1 ]),
        "item type": "metal",
        "quantity": 10
    ]));

    string expected =
        "+-=-=-=-=-=-=-=-=-=-=-=-=-+ Active Trading Contracts +=-=-=-=-=-=-=-=-=-=-=-=-+\n"
        "|   A1: Deliver Iron Ore                                                      |\n"
        "|     Source: Unknown                                                         |\n"
        "|     Destination: Port Alpha     Time Left: expired                          |\n"
        "|     Progress: 0% complete                                                   |\n"
        "|     Delivered: 0 of 10     Cargo ready: 0 of 10 remaining                   |\n"
        "+-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-+ - +-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-+\n";

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    command(getMenuOptionNumber("View Active Contracts"), Player);
    string contractStatus = Player->caughtMessages()[2];

    ExpectEq(expected, contractStatus);
}

/////////////////////////////////////////////////////////////////////////////
void SelectingAvailableContractAcceptsIt()
{
    clearContracts();
    addContract("A1", ([
        "description": "Deliver Iron Ore",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 10
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    command(getMenuOptionNumber("Accept: Deliver Iron Ore"), Player);
    string contractNote = implode(Player->caughtMessages(), "\n");

    // Check for success message
    ExpectSubStringMatch("You have accepted the contract", contractNote);

    // Check that the contract is now in the player's active contracts
    mapping active = Player->getActiveContracts();
    ExpectTrue(member(active, "A1"), "Contract A1 should be in active contracts after acceptance");
    ExpectEq("Port Alpha", active["A1"]["source port"]);
    ExpectEq("Port Beta", active["A1"]["destination"]);
    ExpectFalse(objectp(Player->getVehicleForTradeRun("A1")),
        "Contract acceptance must not silently assign a vehicle");
}

/////////////////////////////////////////////////////////////////////////////
void ReviewingOfferShowsFixedRouteBeforeAcceptance()
{
    clearContracts();
    addContract("A1", ([
        "description": "Deliver Iron Ore",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 10
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    command(getMenuOptionNumber("Review: Deliver Iron Ore"), Player);

    string review = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Source: Port Alpha", review);
    ExpectSubStringMatch("Destination: Port Beta", review);
    ExpectFalse(member(Player->getActiveContracts(), "A1"));

    command(getMenuOptionNumber("Accept: Deliver Iron Ore"), Player);
    ExpectTrue(member(Player->getActiveContracts(), "A1"));
}

/////////////////////////////////////////////////////////////////////////////
private void prepareAssignableContract(string contractId)
{
    Player->failTradingStatePersistenceForTest(0);
    Player->succeedTradingStatePersistenceForTest(1);
    Port->setPortAnchor(
        "/lib/tests/support/environment/mockTradePort.c");
    Port->addTradeRoute("overland", "Vehicle Selector Destination", 5);
    DestinationPort = clone_object(
        "/lib/modules/domains/trading/tradingPort.c");
    DestinationPort->setPortName("Vehicle Selector Destination");
    DestinationPort->setPortAnchor(
        "/lib/tests/support/environment/mockTradePort.c");
    getService("trading")->registerPort(DestinationPort);

    addContract(contractId, ([
        "description": "Deliver Iron Ore",
        "destination": "Vehicle Selector Destination",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 10
    ]));
    ExpectTrue(getService("trading")->acceptContract(Player, "Port Alpha",
        contractId));
}

/////////////////////////////////////////////////////////////////////////////
void AssigningContractVehicleUsesRouteCompatibleFleetSelector()
{
    clearContracts();
    prepareAssignableContract("vehicle_selector_assignment");
    object wagon = Player->addVehicle("wagon", "Port Alpha");
    Player->addVehicle("barge", "Port Alpha");

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    command(getMenuOptionNumber("Assign vehicle: Deliver Iron Ore"), Player);

    string picker = Player->caughtMessage();
    ExpectSubStringMatch("Select Vehicle", picker);
    ExpectSubStringMatch("Wagon \\[overland\\]", picker);
    ExpectSubStringMatch("Barge \\[river\\]", picker);

    command(getMenuOptionNumber("Barge \\[river\\]"), Player);
    ExpectFalse(objectp(Player->getVehicleForTradeRun(
        "vehicle_selector_assignment")),
        "An incompatible vehicle must remain unavailable");

    command(getMenuOptionNumber("Wagon \\[overland\\]"), Player);

    ExpectEq(wagon, Player->getVehicleForTradeRun(
        "vehicle_selector_assignment"));
    ExpectSubStringMatch("Wagon is assigned to the contract",
        implode(Player->caughtMessages(), "\n"));
    ExpectTrue(member(Player->getActiveContracts(),
        "vehicle_selector_assignment"));
}

/////////////////////////////////////////////////////////////////////////////
void CancellingContractVehicleSelectionLeavesAssignmentUnchanged()
{
    clearContracts();
    prepareAssignableContract("vehicle_selector_cancel");
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    command(getMenuOptionNumber("Assign vehicle: Deliver Iron Ore"), Player);
    command(getMenuOptionNumber("Cancel"), Player);

    ExpectFalse(objectp(Player->getVehicleForTradeRun(
        "vehicle_selector_cancel")));
    ExpectTrue(member(Player->getActiveContracts(),
        "vehicle_selector_cancel"));
}

/////////////////////////////////////////////////////////////////////////////
void FailedVehicleAssignmentSaveRollsBackTheContractAssociation()
{
    clearContracts();
    prepareAssignableContract("vehicle_selector_save_failure");
    object wagon = Player->addVehicle("wagon", "Port Alpha");
    Player->failTradingStatePersistenceForTest(1);

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    command(getMenuOptionNumber("Assign vehicle: Deliver Iron Ore"), Player);
    command(getMenuOptionNumber("Wagon \\[overland\\]"), Player);

    ExpectFalse(objectp(Player->getVehicleForTradeRun(
        "vehicle_selector_save_failure")));
    ExpectTrue(member(Player->getVehicles(), wagon) > -1);
    ExpectSubStringMatch("assignment could not be saved and was reverted",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void ExitOptionReturnsToTradingMenu()
{
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    command(getMenuOptionNumber("Return to Trading Menu"), Player);

    ExpectSubStringMatch("You have selected 'Return to Trading Menu'", 
        Player->caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void InvalidSelectionShowsMenuAgain()
{
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    resetPlayerMessages();
    command("999", Player);

    ExpectSubStringMatch("Trading Contracts", Player->caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void UndoIsAvailableInContractsSelector()
{
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    resetPlayerMessages();
    command("undo", Player);

    string message = Player->caughtMessage();
    ExpectTrue(sizeof(message) > 0, "Undo should provide some response");
}

/////////////////////////////////////////////////////////////////////////////
void DescribeOptionShowsDetails()
{
    clearContracts();
    addContract("A1", ([
        "description": "Deliver Iron Ore",
        "destination": "Port Alpha",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 10
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    resetPlayerMessages();
    command("describe 1", Player);

    string message = Player->caughtMessage();
    ExpectTrue(sizeof(message) > 0, "Describe should provide some response");
}

/////////////////////////////////////////////////////////////////////////////
void ContractUrgencyLabelsDisplayCorrectly()
{
    Player->acceptContract("urgent", ([
        "description": "Rush Delivery",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "item type": "metal",
        "quantity": 5
    ]));

    Player->acceptContract("soon", ([
        "description": "Quick Delivery",
        "destination": "Port Gamma",
        "deadline": getService("trading")->generateDeadline(5000),
        "item type": "textile",
        "quantity": 8
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    command(getMenuOptionNumber("View Active Contracts"), Player);

    string contractStatus = implode(Player->caughtMessages(), "\n");

    ExpectSubStringMatch("Rush Delivery", contractStatus);
    ExpectSubStringMatch("Quick Delivery", contractStatus);
    ExpectSubStringMatch("URGENT", contractStatus);
    ExpectSubStringMatch("Soon", contractStatus);
}

/////////////////////////////////////////////////////////////////////////////
void ContractUrgencyIndicatorsAppearInMenu()
{
    clearContracts();
    addContract("urgent", ([
        "description": "Critical Delivery",
        "destination": "Port Zeta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 2
    ]));
    addContract("soon", ([
        "description": "Standard Delivery",
        "destination": "Port Eta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 50,
        "item type": "textile",
        "quantity": 3
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Critical Delivery", message);
    ExpectSubStringMatch("\\[!\\]", message); // Urgency indicator for <= 3 days
    ExpectSubStringMatch("Standard Delivery", message);
}

/////////////////////////////////////////////////////////////////////////////
void ContractProgressCalculatesCorrectly()
{
    clearContracts();
    object vehicle = Player.addVehicle("wagon", "Port Alpha");

    addContract("progress_test", ([
        "description": "Test Progress",
        "destination": "Port Alpha",
        "deadline": getService("trading")->generateDeadline(1000),
        "item type": "metal",
        "quantity": 10
    ]));

    // Accept the contract
    getService("trading")->acceptContract(Player, "Port Alpha", "progress_test");
    Player->assignVehicleToTradeRun("progress_test", vehicle);
    Player->setCurrentLocation("Port Alpha");

    // Add partial cargo to the vehicle
    Player->addCargoToVehicleForTradeRun("progress_test", 
        "/lib/instances/items/materials/metal/iron.c", 5);

    // Deliver the cargo at the port
    Port.deliverContract(Player, "progress_test");

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    command(getMenuOptionNumber("View Active Contracts"), Player);
    string contractStatus = implode(Player->caughtMessages(), "\n");

    ExpectSubStringMatch("Test Progress", contractStatus);
    ExpectSubStringMatch("50% complete", contractStatus);
}

/////////////////////////////////////////////////////////////////////////////
void CargoDoesNotCountTowardContractUntilDelivered()
{
    clearContracts();
    string contractId = "undelivered_cargo";
    object vehicle = Player.addVehicle("wagon", "Port Alpha");
    addContract(contractId, ([
        "description": "Deliver Iron",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 50,
        "item type": "metal",
        "quantity": 3
    ]));
    getService("trading")->acceptContract(Player, "Port Alpha",
        contractId);
    Player->assignVehicleToTradeRun(contractId, vehicle);
    Player->setCurrentLocation("Port Alpha");
    vehicle->addCargo("/lib/instances/items/materials/metal/iron.c", 3);

    mapping active = Player->getActiveContracts();

    ExpectEq("Port Alpha", active[contractId]["source port"]);
    ExpectEq(0, getService("trading")->calculateContractProgress(Player,
        active[contractId]));
}

/////////////////////////////////////////////////////////////////////////////
void ActiveContractSeparatesDeliveredProgressFromCargoReadiness()
{
    clearContracts();
    string contractId = "readiness_split";
    object vehicle = Player.addVehicle("wagon", "Port Alpha");
    mapping contract = ([
        "description": "Iron Readiness",
        "source port": "Port Alpha",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "item type": "metal",
        "quantity": 10,
        "delivered": 2
    ]);
    Player->acceptContract(contractId, contract);
    Player->assignVehicleToTradeRun(contractId, vehicle);
    vehicle->addCargo("/lib/instances/items/materials/metal/iron.c", 3);

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    command(getMenuOptionNumber("View Active Contracts"), Player);

    string readinessDisplay = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Progress: 20% complete", readinessDisplay);
    ExpectSubStringMatch("Delivered: 2 of 10", readinessDisplay);
    ExpectSubStringMatch("Cargo ready: 3 of 8 remaining", readinessDisplay);
}

/////////////////////////////////////////////////////////////////////////////
void ContractDeliveryConsumesOnlyOutstandingCargoOnce()
{
    clearContracts();
    string contractId = "delivery_once";
    string item = "/lib/instances/items/materials/metal/iron.c";
    object vehicle = Player.addVehicle("wagon", "Port Alpha");
    addContract(contractId, ([
        "description": "Deliver Iron",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 50,
        "item type": "metal",
        "quantity": 3
    ]));
    getService("trading")->acceptContract(Player, "Port Alpha",
        contractId);
    Player->assignVehicleToTradeRun(contractId, vehicle);
    vehicle->setLocation("Port Beta");
    Player->setCurrentLocation("Other Port");
    vehicle->addCargo(item, 5);
    Port->reset();

    ExpectEq(0, getService("trading")->deliverContractAtDestination(Player,
        contractId, "Other Port"));
    ExpectEq(5, vehicle->getCargoQuantity(item),
        "Cargo cannot be delivered from the wrong destination");

    Player->setCurrentLocation("Port Beta");
    int delivered = getService("trading")->deliverContractAtDestination(
        Player, contractId, "Port Beta");
    mapping active = Player->getActiveContracts();

    ExpectEq(3, delivered);
    ExpectEq(2, vehicle->getCargoQuantity(item),
        "Only the contract quantity should leave the vehicle");
    ExpectFalse(member(active, contractId),
        "Final delivery closes the contract in the same settlement");
    ExpectEq(0, getService("trading")->deliverContractAtDestination(Player,
        contractId, "Port Beta"),
        "A completed delivery cannot be credited twice");
    ExpectEq(2, vehicle->getCargoQuantity(item),
        "A duplicate delivery must not remove more cargo");
}

/////////////////////////////////////////////////////////////////////////////
void AcceptedOfferKeepsItsTermsAndCanBeDeliveredAfterRotation()
{
    clearContracts();
    string contractId = "rotating_offer";
    string item = "/lib/instances/items/materials/metal/iron.c";
    object vehicle = Player.addVehicle("wagon", "Port Alpha");
    mapping offer = ([
        "description": "Rotating Iron Shipment",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 75,
        "item type": "metal",
        "quantity": 2
    ]);
    addContract(contractId, offer);

    ExpectTrue(getService("trading")->acceptContract(Player, "Port Alpha",
        contractId));
    offer["quantity"] = 1;
    offer["reward"] = 1;
    mapping acceptedContracts = Player->getActiveContracts();
    mapping accepted = acceptedContracts[contractId] + ([]);

    Port->reset();
    mapping currentOffers = Port->getContracts();
    ExpectFalse(member(currentOffers, contractId),
        "Rotating the board removes only the published offer");
    mapping active = Player->getActiveContracts();
    ExpectEq(2, active[contractId]["quantity"],
        "The accepted quantity remains frozen after rotation");
    ExpectEq(75, active[contractId]["reward"],
        "The accepted reward remains frozen after rotation");
    ExpectEq(accepted["destination"], active[contractId]["destination"]);

    Player->assignVehicleToTradeRun(contractId, vehicle);
    Player->setCurrentLocation("Port Beta");
    vehicle->setLocation("Port Beta");
    vehicle->addCargo(item, 2);
    int cashBefore = Player->getCash();

    ExpectEq(2, getService("trading")->deliverContractAtDestination(Player,
        contractId, "Port Beta"),
        "An accepted offer remains deliverable after its board rotates");
    active = Player->getActiveContracts();
    ExpectFalse(member(active, contractId),
        "The full quantity closes the accepted contract");
    ExpectEq(cashBefore + 75, Player->getCash(),
        "The fixed reward is applied with the final delivery");
}

/////////////////////////////////////////////////////////////////////////////
void ActiveContractCanBeDeliveredInPartialAndFinalShipments()
{
    clearContracts();
    string contractId = "selector_delivery";
    string item = "/lib/instances/items/materials/metal/iron.c";
    object vehicle = Player.addVehicle("wagon", "Port Alpha");
    addContract(contractId, ([
        "description": "Iron Shipment",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 75,
        "item type": "metal",
        "quantity": 3
    ]));
    getService("trading")->acceptContract(Player, "Port Alpha",
        contractId);
    Player->assignVehicleToTradeRun(contractId, vehicle);
    Player->setCurrentLocation("Port Beta");
    vehicle->setLocation("Port Beta");
    vehicle->addCargo(item, 1);
    int cashBefore = Player->getCash();

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    ExpectSubStringMatch("Deliver Iron Shipment",
        Player->caughtMessage());
    command(getMenuOptionNumber("Deliver Iron Shipment"), Player);

    mapping active = Player->getActiveContracts();
    ExpectEq(1, active[contractId]["delivered"]);
    ExpectEq(0, vehicle->getCargoQuantity(item));
    ExpectEq(cashBefore, Player->getCash(),
        "A partial delivery must not pay the contract reward");
    ExpectSubStringMatch("33%", implode(Player->caughtMessages(), "\n"));

    vehicle->addCargo(item, 2);
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    command(getMenuOptionNumber("Deliver Iron Shipment"), Player);

    active = Player->getActiveContracts();
    ExpectFalse(member(active, contractId),
        "Completing the shipment should close the active contract");
    ExpectEq(cashBefore + 75, Player->getCash());
    ExpectEq(0, vehicle->getCargoQuantity(item));
    ExpectSubStringMatch("Contract 'Iron Shipment' completed",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void ContractDeliverySaveFailureRollsBackAndCanBeRetriedOnce()
{
    clearContracts();
    string contractId = "delivery_recovery";
    string item = "/lib/instances/items/materials/metal/iron.c";
    object vehicle = Player.addVehicle("wagon", "Port Alpha");
    addContract(contractId, ([
        "description": "Recoverable Iron Shipment",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 75,
        "item type": "metal",
        "quantity": 2
    ]));
    getService("trading")->acceptContract(Player, "Port Alpha",
        contractId);
    Player->assignVehicleToTradeRun(contractId, vehicle);
    Player->setCurrentLocation("Port Beta");
    vehicle->setLocation("Port Beta");
    vehicle->addCargo(item, 1);
    getService("trading")->addTradingExperience(Player, 80);
    int cashBefore = Player->getCash();

    Player->failContractDeliverySettlementForTest(1);
    ExpectEq(-1, getService("trading")->deliverContractAtDestination(Player,
        contractId, "Port Beta"));
    mapping active = Player->getActiveContracts();
    ExpectEq(0, active[contractId]["delivered"],
        "A failed partial snapshot save restores contract progress");
    ExpectEq(1, vehicle->getCargoQuantity(item),
        "A failed partial snapshot save restores the cargo");
    ExpectEq(cashBefore, Player->getCash());
    ExpectEq(80, Player->getTradingExperience());

    Player->failContractDeliverySettlementForTest(0);
    ExpectEq(1, getService("trading")->deliverContractAtDestination(Player,
        contractId, "Port Beta"),
        "A failed partial delivery can be retried");
    active = Player->getActiveContracts();
    ExpectEq(1, active[contractId]["delivered"]);
    ExpectEq(0, vehicle->getCargoQuantity(item));
    ExpectEq(cashBefore, Player->getCash(),
        "Partial deliveries do not pay the final reward");
    ExpectEq(80, Player->getTradingExperience());

    vehicle->addCargo(item, 1);
    Player->failContractDeliverySettlementForTest(1);
    ExpectEq(-1, getService("trading")->deliverContractAtDestination(Player,
        contractId, "Port Beta"));
    active = Player->getActiveContracts();
    ExpectEq(1, active[contractId]["delivered"],
        "A failed final snapshot save keeps the earlier delivery only");
    ExpectEq(1, vehicle->getCargoQuantity(item),
        "A failed final save restores final-shipment cargo");
    ExpectEq(cashBefore, Player->getCash(),
        "A failed final save does not pay the contract reward");
    ExpectEq(80, Player->getTradingExperience(),
        "A failed final save does not grant trading experience");

    Player->failContractDeliverySettlementForTest(0);
    Player->loseContractDeliverySettlementResponseForTest(1);
    ExpectEq(1, getService("trading")->deliverContractAtDestination(Player,
        contractId, "Port Beta"),
        "A lost response is recovered from the durable delivery receipt");
    ExpectFalse(member(Player->getActiveContracts(), contractId));
    ExpectEq(0, vehicle->getCargoQuantity(item));
    ExpectEq(cashBefore + 75, Player->getCash());
    ExpectEq(30, Player->getTradingExperience());

    ExpectEq(0, getService("trading")->deliverContractAtDestination(Player,
        contractId, "Port Beta"),
        "Replaying a completed delivery cannot pay it twice");
    ExpectEq(cashBefore + 75, Player->getCash());
    ExpectEq(30, Player->getTradingExperience());
}

/////////////////////////////////////////////////////////////////////////////
void DecliningOfferHidesItFromThePlayer()
{
    clearContracts();
    addContract("selector_decline", ([
        "description": "Decline Iron Shipment",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 75,
        "item type": "metal",
        "quantity": 2
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    string option = getMenuOptionNumber("Decline: Decline Iron Shipment");
    command(option, Player);

    ExpectSubStringMatch("You declined the contract",
        implode(Player->caughtMessages(), "\n"));
    ExpectFalse(member(getService("trading")->queryAvailableContracts(Player),
        "selector_decline"));
}

/////////////////////////////////////////////////////////////////////////////
void AbandoningUndeliveredContractKeepsVehicleCargo()
{
    clearContracts();
    string contractId = "selector_abandon";
    string item = "/lib/instances/items/materials/metal/iron.c";
    object vehicle = Player.addVehicle("wagon", "Port Alpha");
    addContract(contractId, ([
        "description": "Unstarted Iron Shipment",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 75,
        "item type": "metal",
        "quantity": 2
    ]));
    ExpectTrue(getService("trading")->acceptContract(Player, "Port Alpha",
        contractId));
    ExpectTrue(Player->assignVehicleToTradeRun(contractId, vehicle));
    vehicle->addCargo(item, 3);

    Player->failTradingStatePersistenceForTest(1);
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    command(getMenuOptionNumber("Abandon Unstarted Iron Shipment"), Player);

    ExpectTrue(member(Player->getActiveContracts(), contractId),
        "A failed save must restore the active contract");
    ExpectTrue(Player->getVehicleForTradeRun(contractId) == vehicle,
        "A failed save must restore the contract vehicle");
    ExpectEq(3, vehicle->getCargoQuantity(item),
        "Abandonment must leave cargo untouched");
    ExpectTrue(Port->hasAcceptedContract(Player->RealName(), contractId),
        "A failed save must restore the offer reservation");
    ExpectSubStringMatch("could not be saved, so it and its vehicle "
        "assignment were restored",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void NoActiveContractsShowsMessage()
{
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectFalse(sizeof(regexp(({ message }), "View Active Contracts")) > 0,
        "Should not show active contracts option when player has none");
}

/////////////////////////////////////////////////////////////////////////////
void ActiveContractsWithNoActiveShowsMessage()
{
    Player->acceptContract("test", ([
        "description": "Test Contract",
        "destination": "Port Echo",
        "deadline": getService("trading")->generateDeadline(1000),
        "item type": "metal",
        "quantity": 1
    ]));

    Player->removeActiveContract("test");

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectFalse(sizeof(regexp(({ message }), "View Active Contracts")) > 0,
        "Should not show active contracts option when all contracts are completed");
}

/////////////////////////////////////////////////////////////////////////////
void MenuAlwaysIncludesExit()
{
    clearContracts();
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    string message = Player->caughtMessage();
    ExpectSubStringMatch("Return to Trading Menu", message);

    addContract("A1", ([
        "description": "Deliver Iron Ore",
        "destination": "Port Alpha",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 10
    ]));
    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    message = Player->caughtMessage();
    ExpectSubStringMatch("Return to Trading Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void DescribeWorksForAllMenuOptions()
{
    clearContracts();
    addContract("A1", ([
        "description": "Deliver Iron Ore",
        "destination": "Port Alpha",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 10
    ]));
    Player->acceptContract("A2", ([
        "description": "Deliver Copper",
        "destination": "Port Beta",
        "deadline": getService("trading")->generateDeadline(1000),
        "item type": "metal",
        "quantity": 5
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    int maxOption = to_int(getMenuOptionNumber("Return to Trading Menu"));

    for (int i = 1; i <= maxOption; i++)
    {
        resetPlayerMessages();
        command("describe " + to_string(i), Player);
        string desc = Player->caughtMessage();
        ExpectTrue(sizeof(desc) > 0, "Describe should provide some response for option " + to_string(i));
    }
}

/////////////////////////////////////////////////////////////////////////////
void ExpiredContractsAreNotShown()
{
    clearContracts();
    addContract("expired", ([
        "description": "Expired Delivery",
        "destination": "Port Omega",
        "deadline": ([ "year": 1, "day": 1, "minute": 1 ]), // Clearly expired
        "reward": 100,
        "item type": "metal",
        "quantity": 10
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    string message = Player->caughtMessage();
    ExpectFalse(sizeof(regexp(({ message }), "Expired Delivery")) > 0,
        "Expired contracts should not be shown");
}

/////////////////////////////////////////////////////////////////////////////
void ContractWithZeroQuantityDoesNotCrash()
{
    clearContracts();
    addContract("zero", ([
        "description": "Zero Quantity",
        "destination": "Port Null",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 0
    ]));

    resetPlayerMessages();
    ContractsSelector->initiateSelector(Player);
    string message = Player->caughtMessage();
    ExpectSubStringMatch("Zero Quantity", message);
    // Should not crash or divide by zero
}

/////////////////////////////////////////////////////////////////////////////
void ContractWithMissingFieldsHandledGracefully()
{
    clearContracts();
    addContract("broken", ([
        "description": "Broken Contract"
        // Missing destination, deadline, item type, quantity, reward
    ]));

    resetPlayerMessages();
    string error = catch(ContractsSelector->initiateSelector(Player));
    ExpectSubStringMatch("tradingService.c: Invalid deadline format", error);
}
