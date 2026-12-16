//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Service;
object FleetSelector;

private string DispatchItem =
    "/lib/instances/items/materials/wood/oak.c";

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "addFleetVehicle", "dispatchSnapshot",
        "findOptionByText", "findLastOptionByText",
        "createRecurringOrder" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("dispatchroute%d%d", time(),
        random(1000000000)));
    Player->addPlayerHolding("argalach castle");
    Player->initializeTrader();
    Player->setCurrentLocation("argalach castle");
    Player->addCash(10000);
    Service = getService("holdingFleetDispatch");
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Service->setEncounterForTesting(99, "", ([]));
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(FleetSelector))
    {
        destruct(FleetSelector);
    }
}

/////////////////////////////////////////////////////////////////////////////
private string findOptionByText(string searchText)
{
    string ret = "0";
    string message = Player->caughtMessage();
    if (stringp(message) && sizeof(message))
    {
        foreach (string line in explode(message, "\n"))
        {
            line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
            if (sizeof(regexp(({ line }), searchText)))
            {
                ret = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
                break;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string findLastOptionByText(string searchText)
{
    string ret = "0";
    string message = Player->caughtMessage();
    if (stringp(message) && sizeof(message))
    {
        foreach (string line in explode(message, "\n"))
        {
            line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
            if (sizeof(regexp(({ line }), searchText)))
            {
                ret = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private object addFleetVehicle(string type, string location)
{
    object vehicle = Player->addVehicle(type, location);
    if (objectp(vehicle))
    {
        vehicle->initializeVehicle(
            getService("vehicle")->queryVehicleBlueprint(type));
    }
    return vehicle;
}

/////////////////////////////////////////////////////////////////////////////
private mapping dispatchSnapshot()
{
    mapping domains = Player->snapshotDomainsForTest();
    mapping trader = Player->snapshotTraderForTest();

    return ([
        "holdings": domains["holdings"],
        "henchmen": domains["henchmen"],
        "trader": trader["trader"],
        "runtime domain revision": 0
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping createRecurringOrder(object first, object second,
    int intervalDays)
{
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    string *queue = ({
        Player->getTraderVehicleId(first),
        Player->getTraderVehicleId(second)
    });
    string orderId = sprintf("holding-recurring-%d-%d", time(),
        random(1000000000));
    return Service->createHoldingFleetRecurringOrder(Player, orderId,
        "Eledhel", intervalDays, queue);
}

/////////////////////////////////////////////////////////////////////////////
void ResolvesOnlyRegisteredAuthoredHoldingRoutes()
{
    object vehicle = addFleetVehicle("caravel", "argalach castle");
    string vehicleId = Player->getTraderVehicleId(vehicle);
    mapping result = Service->resolveHoldingFleetDispatchRoute(Player,
        vehicleId, "Eledhel");
    mapping route = result["route"];
    object trading = getService("trading");
    object origin = trading->getPort("argalach castle");
    object destination = trading->getPort("Eledhel");

    ExpectTrue(result["success"]);
    ExpectEq(vehicleId, route["vehicle id"]);
    ExpectEq("argalach castle", route["origin"]);
    ExpectEq("Eledhel", route["destination"]);
    ExpectEq("maritime", route["type"]);
    ExpectEq(1, route["days"]);
    ExpectEq(origin->getPortAnchor(), route["origin anchor"]);
    ExpectEq(destination->getPortAnchor(), route["destination anchor"]);
}

/////////////////////////////////////////////////////////////////////////////
void RejectsUnregisteredRoutesAndMismatchedVehicles()
{
    object ship = addFleetVehicle("caravel", "argalach castle");
    string shipId = Player->getTraderVehicleId(ship);
    mapping missingRoute = Service->resolveHoldingFleetDispatchRoute(Player,
        shipId, "Adurin");
    object wagon = addFleetVehicle("wagon", "argalach castle");
    string wagonId = Player->getTraderVehicleId(wagon);
    mapping wrongVehicle = Service->resolveHoldingFleetDispatchRoute(Player,
        wagonId, "Eledhel");

    ExpectFalse(missingRoute["success"],
        "A registered endpoint is insufficient without an authored leg.");
    ExpectFalse(wrongVehicle["success"],
        "A vehicle must match the registered route type.");
}

/////////////////////////////////////////////////////////////////////////////
void RejectsVehiclesNotBasedAtAnOwnedHolding()
{
    object vehicle = addFleetVehicle("caravel", "Eledhel");
    string vehicleId = Player->getTraderVehicleId(vehicle);
    mapping result = Service->resolveHoldingFleetDispatchRoute(Player,
        vehicleId, "Minlach");

    ExpectFalse(result["success"]);
}

/////////////////////////////////////////////////////////////////////////////
void DueDispatchArrivesOnceAndRestoresHoldingBasedCrew()
{
    object vehicle = addFleetVehicle("caravel", "argalach castle");
    vehicle->addCargo(DispatchItem, 3);
    object worker = Player->addHenchman("argalach castle", ([
        "name": "Holding Sailor",
        "type": "sailor",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    ExpectTrue(getService("vehicleManagement")->assignCrewMember(Player,
        vehicle, "henchman1", worker->rosterId(), "argalach castle"));
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));

    string vehicleId = Player->getTraderVehicleId(vehicle);
    string requestId = sprintf("holding-dispatch-%d-42", time());
    mapping start = Service->startHoldingFleetDispatch(Player, requestId,
        vehicleId, "Eledhel");
    ExpectTrue(start["success"], start["reason"]);
    ExpectTrue(mappingp(start));
    ExpectTrue(mappingp(start["dispatch"]));
    mapping beforeArrival = dispatchSnapshot();
    ExpectTrue(mappingp(beforeArrival));
    int arrivalMinute = start["dispatch"]["arrival minute"];
    mapping arrival = getService("dueWork")->
        processDueWorkSnapshotForTesting(beforeArrival, arrivalMinute);
    mapping replay = getService("dueWork")->
        processDueWorkSnapshotForTesting(arrival["data"], arrivalMinute);
    string workerId = worker->rosterId();

    ExpectTrue(start["success"]);
    ExpectEq("argalach castle", Player->getCurrentLocation(),
        "Dispatch leaves the owner at the holding.");
    ExpectEq("argalach castle", worker->location(),
        "The assigned worker remains based at the holding.");
    ExpectTrue(arrival["success"]);
    ExpectEq(1, arrival["processed"]);
    ExpectEq("arrived", arrival["data"]["trader"]["company"]
        ["holding fleet dispatches"][requestId]["status"]);
    ExpectFalse(replay["changed"],
        "Replaying an arrived snapshot does not repeat arrival.");
    ExpectEq(arrival["data"]["trader"]["vehicles"][0]["item data"],
        replay["data"]["trader"]["vehicles"][0]["item data"]);

    Player->restoreTraderForTest(([
        "trader": arrival["data"]["trader"]
    ]));
    vehicle = Player->getTraderVehicleById(vehicleId);
    worker = Player->getHenchmanById(workerId);

    ExpectTrue(objectp(vehicle));
    ExpectEq("Eledhel", vehicle->getLocation());
    ExpectEq("argalach castle", vehicle->query("home location"));
    ExpectEq("argalach castle", worker->location());
    ExpectEq("vehicle crew", worker->activity());
    ExpectEq(3, vehicle->getCargoQuantity(DispatchItem));
}

/////////////////////////////////////////////////////////////////////////////
void ArrivalCanBeClaimedExactlyOnceIntoItsPortWarehouse()
{
    object vehicle = addFleetVehicle("caravel", "argalach castle");
    vehicle->addCargo(DispatchItem, 3);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    string vehicleId = Player->getTraderVehicleId(vehicle);
    string requestId = sprintf("holding-dispatch-%d-43", time());
    mapping started = Service->startHoldingFleetDispatch(Player, requestId,
        vehicleId, "Eledhel");
    ExpectTrue(started["success"], started["reason"]);
    ExpectTrue(mappingp(started));
    ExpectTrue(mappingp(started["dispatch"]));
    int arrivalMinute = started["dispatch"]["arrival minute"];
    mapping arrival = getService("dueWork")->
        processDueWorkSnapshotForTesting(dispatchSnapshot(), arrivalMinute);

    Player->restoreTraderForTest(([
        "trader": arrival["data"]["trader"]
    ]));
    mapping claimed = Service->claimHoldingFleetDispatch(Player, requestId);
    mapping repeated = Service->claimHoldingFleetDispatch(Player, requestId);
    mapping warehouse = Player->getWarehouseState("Eledhel");
    vehicle = Player->getTraderVehicleById(vehicleId);

    ExpectTrue(started["success"]);
    ExpectTrue(arrival["success"]);
    ExpectTrue(claimed["success"]);
    ExpectTrue(repeated["success"]);
    ExpectEq(3, warehouse["inventory"][DispatchItem]);
    ExpectEq(0, vehicle->getCargoQuantity(DispatchItem),
        "The dispatched cargo is removed only after warehouse credit.");
    ExpectEq("delivered", Service->getHoldingFleetDispatchStatus(Player,
        requestId)["dispatch"]["status"]);
}

/////////////////////////////////////////////////////////////////////////////
void TriggeredEncounterPausesDispatchAndOfflineReplay()
{
    object vehicle = addFleetVehicle("caravel", "argalach castle");
    vehicle->addCargo(DispatchItem, 3);
    object worker = Player->addHenchman("argalach castle", ([
        "name": "Encounter Sailor",
        "type": "sailor",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    ExpectTrue(getService("vehicleManagement")->assignCrewMember(Player,
        vehicle, "henchman1", worker->rosterId(), "argalach castle"));
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(Service->setEncounterForTesting(0, "pirates", ([])));

    string vehicleId = Player->getTraderVehicleId(vehicle);
    string workerId = worker->rosterId();
    string requestId = sprintf("holding-dispatch-%d-45", time());
    mapping started = Service->startHoldingFleetDispatch(Player, requestId,
        vehicleId, "Eledhel");
    mapping dispatch = started["dispatch"];
    mapping due = getService("dueWork")->
        processDueWorkSnapshotForTesting(dispatchSnapshot(),
            dispatch["arrival minute"]);
    mapping replay = getService("dueWork")->
        processDueWorkSnapshotForTesting(due["data"],
            dispatch["arrival minute"]);

    ExpectTrue(started["success"]);
    ExpectEq("encounter", dispatch["status"]);
    ExpectEq("pirates", dispatch["event data"]["type"]);
    ExpectTrue(due["success"]);
    ExpectEq(0, due["processed"],
        "Due work must leave an unresolved encounter paused.");
    ExpectFalse(due["changed"]);
    ExpectFalse(replay["changed"],
        "Replaying due work cannot move a vessel past an encounter.");
    ExpectEq("argalach castle", vehicle->getLocation());
    ExpectEq("encounter", due["data"]["trader"]["company"]
        ["holding fleet dispatches"][requestId]["status"]);

    Player->restoreTraderForTest(([
        "trader": due["data"]["trader"]
    ]));
    vehicle = Player->getTraderVehicleById(vehicleId);
    worker = Player->getHenchmanById(workerId);
    dispatch = Service->getHoldingFleetDispatchStatus(Player,
        requestId)["dispatch"];

    ExpectEq("encounter", dispatch["status"]);
    ExpectEq("argalach castle", vehicle->getLocation());
    ExpectEq("argalach castle", worker->location());
    ExpectEq("vehicle crew", worker->activity());
    ExpectEq("pirates", dispatch["event data"]["type"]);
}

/////////////////////////////////////////////////////////////////////////////
void OwnerResolvesEncounterAndCombatReplayIsIdempotent()
{
    object vehicle = addFleetVehicle("caravel", "argalach castle");
    vehicle->addCargo(DispatchItem, 3);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(Service->setEncounterForTesting(0, "pirates",
        ([ "enemy power": 0 ])));

    string vehicleId = Player->getTraderVehicleId(vehicle);
    string requestId = sprintf("holding-dispatch-%d-46", time());
    mapping started = Service->startHoldingFleetDispatch(Player, requestId,
        vehicleId, "Eledhel");
    mapping dispatch = started["dispatch"];
    int initialStructure = vehicle->getCurrentStructure();

    Player->restoreTraderForTest(([
        "trader": Player->snapshotTraderForTest()["trader"]
    ]));
    vehicle = Player->getTraderVehicleById(vehicleId);
    dispatch = Service->getHoldingFleetDispatchStatus(Player,
        requestId)["dispatch"];
    mapping firstOrder = Service->resolveHoldingFleetDispatchCombat(Player,
        requestId, 1, "guard");
    ExpectTrue(firstOrder["success"], firstOrder["reason"]);
    mapping afterFirstOrder = firstOrder["dispatch"];

    Player->restoreTraderForTest(Player->snapshotTraderForTest());
    vehicle = Player->getTraderVehicleById(vehicleId);
    afterFirstOrder = Service->getHoldingFleetDispatchStatus(Player,
        requestId)["dispatch"];
    int damagedStructure = vehicle->getCurrentStructure();
    mapping replay = Service->resolveHoldingFleetDispatchCombat(Player,
        requestId, 1, "guard");

    ExpectTrue(started["success"]);
    ExpectEq("encounter", dispatch["status"]);
    ExpectEq(2, afterFirstOrder["encounter round"]);
    ExpectTrue(replay["success"]);
    ExpectTrue(replay["replayed"]);
    ExpectEq(damagedStructure, vehicle->getCurrentStructure(),
        "Replaying an applied combat round cannot repeat its damage.");
    ExpectEq("argalach castle", Player->getCurrentLocation());
    ExpectEq("argalach castle", vehicle->getLocation());

    for (int round = 2; round <= 3 &&
        afterFirstOrder["status"] == "encounter"; round++)
    {
        mapping nextOrder = Service->resolveHoldingFleetDispatchCombat(
            Player, requestId, round, "guard");
        ExpectTrue(nextOrder["success"]);
        afterFirstOrder = nextOrder["dispatch"];
    }

    ExpectEq("in transit", afterFirstOrder["status"],
        "Combat victory resumes the original dispatch route.");
    ExpectTrue(vehicle->getCurrentStructure() <= initialStructure);
    ExpectEq("argalach castle", Player->getCurrentLocation());
    ExpectEq("argalach castle", vehicle->getLocation());
}

/////////////////////////////////////////////////////////////////////////////
void FleetMenuOpensTheSavedEncounterForOwnerResolution()
{
    object vehicle = addFleetVehicle("caravel", "argalach castle");
    vehicle->addCargo(DispatchItem, 3);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(Service->setEncounterForTesting(0, "pirates", ([])));

    string vehicleId = Player->getTraderVehicleId(vehicle);
    string requestId = sprintf("holding-dispatch-%d-47", time());
    mapping started = Service->startHoldingFleetDispatch(Player, requestId,
        vehicleId, "Eledhel");
    FleetSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleSelector.c");
    FleetSelector->setLocation("argalach castle");
    move_object(FleetSelector, Player);
    FleetSelector->initiateSelector(Player);

    string resolveOption = findOptionByText("Resolve pirates encounter");
    int notificationCount = sizeof(regexp(Player->caughtMessages(),
        "Your delegated dispatch .* encountered pirates"));
    FleetSelector->initiateSelector(Player);
    ExpectTrue(started["success"]);
    ExpectTrue(resolveOption != "0",
        "An encounter pause is exposed from the holding fleet menu.");
    ExpectEq(1, notificationCount,
        "The owner is notified that the encounter needs resolution.");
    ExpectEq(notificationCount, sizeof(regexp(Player->caughtMessages(),
        "Your delegated dispatch .* encountered pirates")),
        "Reopening the menu does not repeat the encounter notice.");
    if (resolveOption != "0")
    {
        command(resolveOption, Player);
    }

    string guardOption = findOptionByText("Guard against");
    ExpectTrue(guardOption != "0",
        "The existing travel event menu offers combat orders.");
    if (guardOption != "0")
    {
        command(guardOption, Player);
    }
    mapping dispatch = Service->getHoldingFleetDispatchStatus(Player,
        requestId)["dispatch"];

    ExpectEq("encounter", dispatch["status"]);
    ExpectEq(2, dispatch["encounter round"]);
    ExpectEq("argalach castle", Player->getCurrentLocation());
    ExpectEq("argalach castle", vehicle->getLocation());
}

/////////////////////////////////////////////////////////////////////////////
void ABlockedAuthoredRouteDoesNotCreateDispatchState()
{
    object vehicle = addFleetVehicle("caravel", "argalach castle");
    vehicle->addCargo(DispatchItem, 3);
    string vehicleId = Player->getTraderVehicleId(vehicle);
    string requestId = sprintf("holding-dispatch-%d-44", time());
    mapping result = Service->startHoldingFleetDispatch(Player, requestId,
        vehicleId, "Adurin");

    ExpectFalse(result["success"]);
    ExpectEq("argalach castle", vehicle->getLocation());
    ExpectEq(3, vehicle->getCargoQuantity(DispatchItem));
    ExpectEq(([]), Service->getOwnerHoldingFleetDispatches(Player));
}

/////////////////////////////////////////////////////////////////////////////
void RecurringShipmentWaitsForClaimAndStopsAfterItsPreloadedQueue()
{
    object first = addFleetVehicle("caravel", "argalach castle");
    object second = addFleetVehicle("caravel", "argalach castle");
    first->addCargo(DispatchItem, 1);
    second->addCargo(DispatchItem, 1);
    mapping created = createRecurringOrder(first, second, 1);
    ExpectTrue(created["success"], created["reason"]);
    mapping order = created["order"];
    int firstDue = order["next dispatch minute"];
    mapping beforeDue = Service->processDueHoldingFleetRecurringOrders(
        Player, firstDue - 1);
    mapping routeResult = Service->resolveHoldingFleetDispatchRoute(Player,
        Player->getTraderVehicleId(first), "Eledhel");
    ExpectTrue(routeResult["success"]);
    ExpectTrue(Service->setEncounterForTesting(
        routeResult["route"]["danger"], "", ([])));
    mapping started = getService("dueWork")->
        processDueWorkSnapshotForTesting(dispatchSnapshot(), firstDue);
    mapping startedOrder = started["data"]["trader"]["company"]
        ["holding fleet recurring orders"][order["order id"]];
    string firstRequest = order["run request ids"][0];
    mapping afterStart = started["data"]["trader"]["company"]
        ["holding fleet dispatches"][firstRequest];
    int secondDue = startedOrder["next dispatch minute"];
    mapping arrival = getService("dueWork")->
        processDueWorkSnapshotForTesting(started["data"],
            afterStart["arrival minute"]);
    mapping arrivalOrder = arrival["data"]["trader"]["company"]
        ["holding fleet recurring orders"][order["order id"]];

    ExpectTrue(beforeDue["success"]);
    ExpectEq(0, beforeDue["processed"],
        "The first run waits for its configured interval.");
    ExpectEq("", order["active run"]);
    ExpectTrue(started["success"]);
    ExpectEq("in transit", afterStart["status"]);
    ExpectEq(order["order id"], afterStart["recurring order id"]);
    ExpectEq(firstRequest,
        arrivalOrder["active run"],
        "The second vehicle remains queued until this cargo is claimed.");
    ExpectEq(1, sizeof(arrival["data"]["trader"]["company"]
        ["holding fleet dispatches"]));

    Player->restoreTraderForTest(([
        "trader": arrival["data"]["trader"]
    ]));
    mapping claimed = Service->claimHoldingFleetDispatch(Player,
        firstRequest);
    mapping ready = getService("dueWork")->
        processDueWorkSnapshotForTesting(dispatchSnapshot(), secondDue);
    string secondRequest = order["run request ids"][1];
    mapping secondRun = ready["data"]["trader"]["company"]
        ["holding fleet dispatches"][secondRequest];

    ExpectTrue(arrival["success"]);
    ExpectEq("arrived", arrival["data"]["trader"]["company"]
        ["holding fleet dispatches"][firstRequest]["status"]);
    ExpectTrue(claimed["success"]);
    ExpectTrue(ready["success"]);
    ExpectEq("in transit", secondRun["status"]);
    object firstDeliveredVehicle = Player->getTraderVehicleById(
        order["vehicle queue"][0]);
    object nextQueuedVehicle = Player->getTraderVehicleById(
        order["vehicle queue"][1]);
    ExpectEq("Eledhel", firstDeliveredVehicle->getLocation(),
        "A claimed run is not automatically routed back.");
    ExpectEq("argalach castle", nextQueuedVehicle->getLocation());
    ExpectEq(2, sizeof(ready["data"]["trader"]["company"]
        ["holding fleet dispatches"]));

    mapping secondArrival = getService("dueWork")->
        processDueWorkSnapshotForTesting(ready["data"],
            secondRun["arrival minute"]);
    Player->restoreTraderForTest(([
        "trader": secondArrival["data"]["trader"]
    ]));
    mapping finalClaim = Service->claimHoldingFleetDispatch(Player,
        secondRequest);
    mapping finalOrders =
        Service->getOwnerHoldingFleetRecurringOrders(Player);
    mapping finalOrder = finalOrders[order["order id"]];
    mapping finalWarehouse = Player->getWarehouseState("Eledhel");

    ExpectTrue(secondArrival["success"]);
    ExpectTrue(finalClaim["success"]);
    ExpectEq("stopped", finalOrder["status"]);
    ExpectEq(2, finalOrder["next index"]);
    ExpectEq(2, finalWarehouse["inventory"][DispatchItem]);
}

/////////////////////////////////////////////////////////////////////////////
void RecurringShipmentPausesOnEncounterWithoutSpendingForResolution()
{
    object first = addFleetVehicle("caravel", "argalach castle");
    object second = addFleetVehicle("caravel", "argalach castle");
    first->addCargo(DispatchItem, 1);
    second->addCargo(DispatchItem, 1);
    mapping created = createRecurringOrder(first, second, 1);
    int cashBeforeDispatch = getService("trading")->getTradingCash(Player);
    mapping order = created["order"];
    ExpectTrue(Service->setEncounterForTesting(0, "pirates", ([])));

    mapping due = getService("dueWork")->
        processDueWorkSnapshotForTesting(dispatchSnapshot(),
            order["next dispatch minute"]);
    mapping savedOrder = due["data"]["trader"]["company"]
        ["holding fleet recurring orders"][order["order id"]];
    string requestId = savedOrder["active run"];
    mapping dispatch = due["data"]["trader"]["company"]
        ["holding fleet dispatches"][requestId];
    Player->restoreTraderForTest(([
        "trader": due["data"]["trader"]
    ]));
    int notice = Service->markHoldingFleetRecurringNoticeSent(Player,
        order["order id"]);

    ExpectTrue(created["success"], created["reason"]);
    ExpectTrue(due["success"]);
    ExpectEq("paused", savedOrder["status"]);
    ExpectEq("encounter", dispatch["status"]);
    ExpectEq("pirates", dispatch["event data"]["type"]);
    ExpectEq(cashBeforeDispatch,
        getService("trading")->getTradingCash(Player),
        "Recurring work never spends to resolve an encounter.");
    ExpectEq(1, notice);
    ExpectEq(0, Service->markHoldingFleetRecurringNoticeSent(Player,
        order["order id"]));
}

/////////////////////////////////////////////////////////////////////////////
void RecurringShipmentPausesWhenArrivalWarehouseCapacityIsBlocked()
{
    object first = addFleetVehicle("caravel", "argalach castle");
    object second = addFleetVehicle("caravel", "argalach castle");
    first->addCargo(DispatchItem, 1);
    second->addCargo(DispatchItem, 1);
    mapping created = createRecurringOrder(first, second, 1);
    mapping order = created["order"];
    mapping started = getService("dueWork")->
        processDueWorkSnapshotForTesting(dispatchSnapshot(),
            order["next dispatch minute"]);
    string requestId = order["run request ids"][0];
    mapping dispatch = started["data"]["trader"]["company"]
        ["holding fleet dispatches"][requestId];
    Player->restoreTraderForTest(([
        "trader": started["data"]["trader"]
    ]));
    mapping warehouse = Player->getWarehouseState("Eledhel");
    warehouse["capacity"] = 0;
    Player->setWarehouseState("Eledhel", warehouse);

    mapping arrived = getService("dueWork")->
        processDueWorkSnapshotForTesting(dispatchSnapshot(),
            dispatch["arrival minute"]);
    mapping paused = arrived["data"]["trader"]["company"]
        ["holding fleet recurring orders"][order["order id"]];

    ExpectTrue(created["success"], created["reason"]);
    ExpectTrue(started["success"]);
    ExpectTrue(arrived["success"]);
    ExpectEq("arrived", arrived["data"]["trader"]["company"]
        ["holding fleet dispatches"][requestId]["status"]);
    ExpectEq("paused", paused["status"]);
    ExpectSubStringMatch("capacity", paused["notice reason"]);

    Player->restoreTraderForTest(([
        "trader": arrived["data"]["trader"]
    ]));
    ExpectEq(1, Service->markHoldingFleetRecurringNoticeSent(Player,
        order["order id"]));
    warehouse = Player->getWarehouseState("Eledhel");
    warehouse["capacity"] = 10000;
    Player->setWarehouseState("Eledhel", warehouse);
    mapping claim = Service->claimHoldingFleetDispatch(Player, requestId);
    ExpectTrue(claim["success"]);
    mapping resumed = Service->resumeHoldingFleetRecurringOrder(Player,
        order["order id"]);
    mapping savedOrders =
        Service->getOwnerHoldingFleetRecurringOrders(Player);
    mapping savedOrder = savedOrders[order["order id"]];
    ExpectTrue(resumed["success"], resumed["reason"]);
    ExpectEq("active", savedOrder["status"]);
    ExpectEq(1, savedOrder["next index"]);
}

/////////////////////////////////////////////////////////////////////////////
void RecurringShipmentPausesAndNotifiesWhenNextVehicleIsUnavailable()
{
    object first = addFleetVehicle("caravel", "argalach castle");
    object second = addFleetVehicle("caravel", "argalach castle");
    first->addCargo(DispatchItem, 1);
    second->addCargo(DispatchItem, 1);
    mapping created = createRecurringOrder(first, second, 1);
    mapping order = created["order"];
    first->setLocation("Eledhel");

    mapping due = getService("dueWork")->
        processDueWorkSnapshotForTesting(dispatchSnapshot(),
            order["next dispatch minute"]);
    mapping savedOrder = due["data"]["trader"]["company"]
        ["holding fleet recurring orders"][order["order id"]];
    Player->restoreTraderForTest(([
        "trader": due["data"]["trader"]
    ]));
    int notice = Service->markHoldingFleetRecurringNoticeSent(Player,
        order["order id"]);

    ExpectTrue(created["success"], created["reason"]);
    ExpectTrue(due["success"]);
    ExpectEq("paused", savedOrder["status"]);
    ExpectEq("", savedOrder["active run"]);
    ExpectSubStringMatch("vehicle", savedOrder["notice reason"]);
    ExpectEq(1, notice);
}

/////////////////////////////////////////////////////////////////////////////
void OwnerCanSelectRecurringShipmentQueueFromFleetMenu()
{
    object first = addFleetVehicle("caravel", "argalach castle");
    object second = addFleetVehicle("caravel", "argalach castle");
    first->addCargo(DispatchItem, 1);
    second->addCargo(DispatchItem, 1);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));

    FleetSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleSelector.c");
    FleetSelector->setLocation("argalach castle");
    move_object(FleetSelector, Player);
    FleetSelector->initiateSelector(Player);
    string createOption =
        findLastOptionByText("Create Recurring Shipment Batch");
    ExpectTrue(createOption != "0",
        "The owner opts in from the local fleet menu.");
    if (createOption != "0")
    {
        command(createOption, Player);
    }

    string destinationOption = findLastOptionByText("Ship to Eledhel");
    ExpectTrue(destinationOption != "0");
    if (destinationOption != "0")
    {
        command(destinationOption, Player);
    }
    string intervalOption =
        findLastOptionByText("Every 1 in-game day");
    ExpectTrue(intervalOption != "0");
    if (intervalOption != "0")
    {
        command(intervalOption, Player);
    }

    string firstVehicle = findLastOptionByText("Queue .*");
    ExpectTrue(firstVehicle != "0");
    if (firstVehicle != "0")
    {
        command(firstVehicle, Player);
    }
    string secondVehicle = findLastOptionByText("Queue .*");
    ExpectTrue(secondVehicle != "0");
    if (secondVehicle != "0")
    {
        command(secondVehicle, Player);
    }

    string confirmOption =
        findLastOptionByText("Create 2-vehicle recurring batch");
    ExpectTrue(confirmOption != "0");
    if (confirmOption != "0")
    {
        command(confirmOption, Player);
    }

    mapping orders = Service->getOwnerHoldingFleetRecurringOrders(Player);
    ExpectEq(1, sizeof(orders));
    if (sizeof(orders))
    {
        mapping order;
        foreach (string orderId, mapping candidate in orders)
        {
            order = candidate;
        }
        ExpectEq("active", order["status"]);
        ExpectEq(1, order["interval days"]);
        ExpectEq(2, sizeof(order["vehicle queue"]));
    }
}

/////////////////////////////////////////////////////////////////////////////
void RecurringOrderBoundsIntervalAndRejectsDuplicateVehicles()
{
    object first = addFleetVehicle("caravel", "argalach castle");
    object second = addFleetVehicle("caravel", "argalach castle");
    first->addCargo(DispatchItem, 1);
    second->addCargo(DispatchItem, 1);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    string firstId = Player->getTraderVehicleId(first);
    string secondId = Player->getTraderVehicleId(second);

    mapping badInterval = Service->createHoldingFleetRecurringOrder(Player,
        sprintf("holding-recurring-%d-%d", time(), 100),
        "Eledhel", 31, ({ firstId, secondId }));
    mapping duplicateVehicle = Service->createHoldingFleetRecurringOrder(
        Player, sprintf("holding-recurring-%d-%d", time(), 101),
        "Eledhel", 1, ({ firstId, firstId }));

    ExpectFalse(badInterval["success"]);
    ExpectFalse(duplicateVehicle["success"]);
    ExpectEq(([]), Service->getOwnerHoldingFleetRecurringOrders(Player));
    ExpectEq(1, first->getCargoQuantity(DispatchItem));
    ExpectEq(1, second->getCargoQuantity(DispatchItem));
}

/////////////////////////////////////////////////////////////////////////////
void StoppingRecurringOrderReleasesItsUnstartedQueue()
{
    object first = addFleetVehicle("caravel", "argalach castle");
    object second = addFleetVehicle("caravel", "argalach castle");
    first->addCargo(DispatchItem, 1);
    second->addCargo(DispatchItem, 1);
    mapping created = createRecurringOrder(first, second, 1);
    string orderId = created["order"]["order id"];

    ExpectTrue(created["success"], created["reason"]);
    ExpectTrue(Service->isVehicleLockedForDispatch(Player, first));
    ExpectTrue(Service->isVehicleLockedForDispatch(Player, second));
    mapping stopped = Service->stopHoldingFleetRecurringOrder(Player,
        orderId);
    ExpectTrue(stopped["success"]);
    ExpectFalse(Service->isVehicleLockedForDispatch(Player, first));
    ExpectFalse(Service->isVehicleLockedForDispatch(Player, second));
}
