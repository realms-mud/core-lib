//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Trader;
object Vehicle;
object MarketPort;
object Buyer;
object BuyerVehicle;
private int completedShipmentEvents;
private mapping journeyAtShipmentEvent = ([]);

/////////////////////////////////////////////////////////////////////////////
public void onHaulingOrderCompleted(object user, mixed message)
{
    if (objectp(user))
    {
        completedShipmentEvents++;
        journeyAtShipmentEvent = user->getTravelJourneyState();
    }
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "onHaulingOrderCompleted" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Trader = clone_object(
        "/lib/tests/support/services/haulingTestTrader.c");
    Trader->initializeTrader();
    completedShipmentEvents = 0;
    journeyAtShipmentEvent = ([]);
    Trader->registerEventHandler("onHaulingOrderCompleted");
    ExpectTrue(Trader->registerEvent(this_object()),
        "The test observes shipment completion events");
    Trader->setCurrentLocation("Eledhel");
    Vehicle = Trader->addVehicle("caravel", "Eledhel");
    Vehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("caravel"));
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Trader))
    {
        destruct(Trader);
    }
    if (objectp(MarketPort))
    {
        destruct(MarketPort);
    }
    if (objectp(Buyer))
    {
        destruct(Buyer);
    }
}

/////////////////////////////////////////////////////////////////////////////
void PartialArrivalSaleKeepsAndRetriesTheUnfilledCargo()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    Vehicle->addCargo(oak, 7);
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    string portName = sprintf("Hauling Test Port %d", random(1000000000));
    MarketPort->setPortName(portName);
    MarketPort->configureLocalMarketItemWithBudget(oak, 1.0, 8, 10, 0,
        1000000);
    getService("trading")->registerPort(MarketPort);

    string journeyId = sprintf("haul-partial-%d-%d", time(),
        random(1000000000));
    mapping routeInfo = ([ "type": "maritime", "days": 0, "danger": 0 ]);
    mapping policy = ([
        "item": oak,
        "max batch": 5,
        "reserve floor": 2,
        "minimum sell price": 0,
        "allow partial fill": 1,
        "failure policy": "pause"
    ]);
    object travel = getService("travel");
    ExpectTrue(travel->beginHaulingJourney(Trader, journeyId, "Eledhel",
        portName, routeInfo, 0, Vehicle, ([]), policy));

    Trader->setCurrentLocation(portName);
    Vehicle->setLocation(portName);
    ExpectTrue(travel->completeJourney(Trader, journeyId, 1));

    mapping journey = Trader->getTravelJourneyState();
    ExpectEq("blocked", journey["hauling order"]["status"]);
    ExpectEq(2, journey["hauling order"]["sold quantity"]);
    ExpectEq(5, Vehicle->getCargoQuantity(oak));
    ExpectEq(10, MarketPort->getLocalMarketStock(oak));
    ExpectTrue(Trader->getCash() > 0);
    ExpectEq(0, completedShipmentEvents,
        "A partially filled order does not announce shipment completion");
    ExpectFalse(travel->completeJourney(Trader, journeyId, 1),
        "Arrival callbacks cannot settle the shipment twice");
    ExpectTrue(travel->retryHaulingOrder(Trader));
    ExpectEq(5, Vehicle->getCargoQuantity(oak),
        "The unfilled cargo remains aboard when the market is full");
    journey = Trader->getTravelJourneyState();
    ExpectEq("blocked", journey["hauling order"]["status"]);
    ExpectSubStringMatch("no capacity or merchant funds",
        journey["hauling order"]["wait reason"]);
}

/////////////////////////////////////////////////////////////////////////////
void BlockedHaulingOrderCarriesUnfilledQuantityAcrossMarketRecovery()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    Vehicle->addCargo(oak, 7);
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    string portName = sprintf("Hauling Recovery Port %d",
        random(1000000000));
    MarketPort->setPortName(portName);
    MarketPort->configureLocalMarketItemWithBudget(oak, 1.0, 8, 10, 0,
        1000000);
    getService("trading")->registerPort(MarketPort);

    string journeyId = sprintf("haul-recovery-%d-%d", time(),
        random(1000000000));
    mapping routeInfo = ([ "type": "maritime", "days": 0, "danger": 0 ]);
    mapping policy = ([
        "item": oak,
        "max batch": 5,
        "reserve floor": 2,
        "minimum sell price": 0,
        "allow partial fill": 1,
        "failure policy": "pause"
    ]);
    object travel = getService("travel");
    ExpectTrue(travel->beginHaulingJourney(Trader, journeyId, "Eledhel",
        portName, routeInfo, 0, Vehicle, ([]), policy));

    Trader->setCurrentLocation(portName);
    Vehicle->setLocation(portName);
    ExpectTrue(travel->completeJourney(Trader, journeyId, 1));
    mapping order = Trader->getTravelJourneyState()["hauling order"];
    ExpectEq("blocked", order["status"]);
    ExpectEq(2, order["sold quantity"]);
    ExpectEq(5, Vehicle->getCargoQuantity(oak));

    Buyer = clone_object(
        "/lib/tests/support/services/haulingTestTrader.c");
    Buyer->initializeTrader();
    Buyer->setCurrentLocation(portName);
    Buyer->addCash(1000000);
    BuyerVehicle = Buyer->addVehicle("caravel", portName);
    BuyerVehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("caravel"));
    mapping purchaseQuote = getService("trading")->quoteLocalMarketOrder(
        MarketPort, oak, 3, "buy");
    mapping allocation = ([ "recovery buyer": ([
        "object": BuyerVehicle,
        "quantity": 3
    ]) ]);
    ExpectTrue(getService("trading")->processLocalMarketOrder(Buyer,
        MarketPort, purchaseQuote["id"], allocation));
    ExpectTrue(travel->retryHaulingOrder(Trader));
    order = Trader->getTravelJourneyState()["hauling order"];
    ExpectEq("complete", order["status"]);
    ExpectEq(5, order["sold quantity"]);
    ExpectEq(2, Vehicle->getCargoQuantity(oak),
        "The approved reserve remains aboard after the carried order closes");
    ExpectEq(1, completedShipmentEvents,
        "Retrying a blocked order announces its successful completion");
    ExpectEq("arrived", journeyAtShipmentEvent["status"],
        "The completion event follows the saved journey arrival");
    ExpectEq("complete",
        journeyAtShipmentEvent["hauling order"]["status"],
        "The completion event follows the saved order status");
}

/////////////////////////////////////////////////////////////////////////////
void HaulingOrderPersistsLimitsAndBlocksBelowItsPriceFloor()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    Vehicle->addCargo(oak, 7);
    string journeyId = sprintf("haul-price-floor-%d-%d", time(),
        random(1000000000));
    mapping routeInfo = ([
        "type": "maritime",
        "days": 0,
        "danger": 0,
        "destination anchor": ""
    ]);
    mapping policy = ([
        "item": oak,
        "max batch": 5,
        "reserve floor": 2,
        "minimum sell price": 999999,
        "allow partial fill": 1,
        "failure policy": "pause"
    ]);
    object travel = getService("travel");
    ExpectTrue(travel->beginHaulingJourney(Trader, journeyId, "Eledhel",
        "Ethyl-Tirath", routeInfo, 0, Vehicle, ([]), policy));

    mapping journey = Trader->getTravelJourneyState();
    ExpectEq(5, journey["hauling order"]["quantity"]);
    ExpectEq(2, journey["hauling order"]["reserve floor"]);
    ExpectEq(999999,
        journey["hauling order"]["minimum sell price"]);
    ExpectEq(5, journey["hauling order"]["max batch"]);
    ExpectEq(1, journey["hauling order"]["allow partial fill"]);
    ExpectEq("pause", journey["hauling order"]["failure policy"]);
    ExpectTrue(travel->validJourney(journey,
        ([ "vehicle-0": Vehicle ])));
    ExpectFalse(travel->beginHaulingJourney(Trader, journeyId, "Eledhel",
        "Ethyl-Tirath", routeInfo, 0, Vehicle, ([]), policy),
        "The same order ID cannot dispatch twice");

    Trader->setCurrentLocation("Ethyl-Tirath");
    Vehicle->setLocation("Ethyl-Tirath");
    ExpectTrue(travel->completeJourney(Trader, journeyId, 1));

    journey = Trader->getTravelJourneyState();
    ExpectEq("arrived", journey["status"]);
    ExpectEq("blocked", journey["hauling order"]["status"]);
    ExpectSubStringMatch("below the approved minimum",
        journey["hauling order"]["wait reason"]);
    ExpectEq(7, Vehicle->getCargoQuantity(oak),
        "Cargo remains aboard when the live price violates its floor");
    ExpectTrue(travel->retryHaulingOrder(Trader));
    ExpectEq(7, Vehicle->getCargoQuantity(oak),
        "Retrying a blocked order cannot sell below the approved floor");
}
