//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Recovered;
object Selector;
object OriginPort;
object DestinationPort;
object SchedulePort;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "playerSnapshot", "departedJourney",
        "pendingVehicleComponentSnapshot", "restoreVehicleRecordForTest" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("duework%d%d", time(), random(1000000000)));
    Player->addPlayerHolding("eledhel trading post");
    Player->initializeTrader();
    Player->setCurrentLocation("Eledhel");
}

/////////////////////////////////////////////////////////////////////////////
private mapping playerSnapshot()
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
private mapping resourceSiteOrder(string siteIdentity, int reserve,
    int capacity)
{
    return ([
        "version": 1,
        "site identity": siteIdentity,
        "site key": "test-coppice",
        "resource id": "test-wood",
        "resource name": "wood",
        "product": "/lib/instances/items/materials/wood/ash.c",
        "worker role": "forester",
        "source total": reserve,
        "source remaining": reserve,
        "quantity per hour": 3,
        "stock": 0,
        "capacity": capacity,
        "last processed": time() - 20 * 3600,
        "assigned workers": ([ "forester": 0, "foreman": 0 ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping departedJourney(int arrivalMinute)
{
    object vehicle = Player->addVehicle("caravel", "Eledhel");
    mapping blueprint =
        getService("vehicle")->queryVehicleBlueprint("caravel");
    vehicle->initializeVehicle(blueprint);

    mapping routeInfo = ([
        "type": "maritime",
        "days": 0,
        "danger": 0
    ]);
    string requestId = sprintf("due-journey-%d-%d", time(),
        random(1000000000));
    getService("travel")->beginJourney(Player, requestId, "Eledhel",
        "Ethyl-Tirath", routeInfo, 0, vehicle, ([]));
    mapping snapshot = playerSnapshot();
    snapshot["trader"]["company"]["journey"]["arrival minute"] =
        arrivalMinute;
    return snapshot;
}

/////////////////////////////////////////////////////////////////////////////
private mapping pendingVehicleComponentSnapshot(int completion)
{
    object vehicle = Player->addVehicle("wagon", "eledhel trading post");
    vehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("wagon"));
    vehicle->set("pending construction", ([
        "cargo1": ([
            "component": "wagon cargo bed",
            "construction started": time() - 60,
            "construction completion": completion,
            "materials": ([ "wood": "oak" ]),
            "workers": ([
                "builder": ([
                    "pending-worker": ([
                        "object": Player,
                        "worker id": "pending-worker",
                        "worker name": "Pending Component Worker",
                        "level": 1
                    ])
                ])
            ])
        ])
    ]));
    return playerSnapshot();
}

/////////////////////////////////////////////////////////////////////////////
private object restoreVehicleRecordForTest(mapping record)
{
    object vehicle = clone_object("/lib/items/vehicle.c");
    vehicle->set("all", record["item data"]);
    vehicle->set("current structure", record["current structure"]);
    return vehicle;
}

/////////////////////////////////////////////////////////////////////////////
void OfflineResourceSiteProductionIsBoundedFiniteAndReplaySafe()
{
    string siteIdentity =
        "/areas/test-resource-sites/region.c|2x5|test-coppice|test-wood";
    object forester = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Coppice Worker",
        "type": "forester",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Coppice Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    Player->seedDomainResourceSiteWorkOrderForTest("eledhel trading post",
        siteIdentity, resourceSiteOrder(siteIdentity, 5, 50));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "eledhel trading post", siteIdentity,
        forester->rosterId()));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "eledhel trading post", siteIdentity,
        foreman->rosterId()));
    Player->setDomainResourceSiteProductionTimeForTest(
        "eledhel trading post", siteIdentity, time() - 20 * 3600);

    mapping snapshot = playerSnapshot();
    mapping first = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    mapping replay = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    mapping firstOrder = first["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];
    mapping replayOrder = replay["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];

    ExpectTrue(first["success"]);
    ExpectEq(5, firstOrder["stock"],
        "Offline production consumes no more than the finite reserve");
    ExpectEq(0, firstOrder["source remaining"]);
    ExpectEq(firstOrder["stock"], replayOrder["stock"],
        "Replaying an uncommitted snapshot does not duplicate production");
    ExpectEq(firstOrder["last processed"], replayOrder["last processed"]);

    mapping cappedSnapshot = deep_copy(first["data"]);
    cappedSnapshot["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["source remaining"] = 50;
    cappedSnapshot["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["capacity"] = 4;
    cappedSnapshot["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["stock"] = 0;
    mapping capped = getService("dueWork")->
        processDueWorkSnapshotForTesting(cappedSnapshot,
            getService("environment")->worldMinute());
    mapping cappedOrder = capped["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];
    ExpectEq(4, cappedOrder["stock"]);
    ExpectEq(4, cappedOrder["capacity"]);
    ExpectTrue(capped["changed"]);
}

/////////////////////////////////////////////////////////////////////////////
void DueVehicleComponentRecoveryIsPersistedAndReplaySafe()
{
    mapping snapshot = pendingVehicleComponentSnapshot(time() - 1);
    mapping first = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    mapping replay = getService("dueWork")->processDueWorkSnapshotForTesting(
        first["data"], getService("environment")->worldMinute());
    mapping repeated = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    object vehicle = restoreVehicleRecordForTest(
        first["data"]["trader"]["vehicles"][0]);

    ExpectTrue(first["success"]);
    ExpectTrue(first["changed"]);
    ExpectEq(1, first["processed"]);
    ExpectEq("wagon cargo bed", vehicle->getComponents()["cargo1"]);
    ExpectEq("oak",
        vehicle->getComponentMaterials("cargo1")["wood"]);
    ExpectEq(0, sizeof(vehicle->query("pending construction")));
    ExpectTrue(replay["success"]);
    ExpectFalse(replay["changed"]);
    ExpectEq(0, replay["processed"]);
    ExpectEq(first["data"]["trader"]["vehicles"][0]["item data"],
        replay["data"]["trader"]["vehicles"][0]["item data"]);
    ExpectEq(1, sizeof(repeated["data"]["trader"]["vehicles"]));
    ExpectEq(first["data"]["trader"]["vehicles"][0]["item data"],
        repeated["data"]["trader"]["vehicles"][0]["item data"]);
    destruct(vehicle);
}

/////////////////////////////////////////////////////////////////////////////
void NotDueVehicleComponentRecoveryPreservesSavedRecord()
{
    mapping snapshot = pendingVehicleComponentSnapshot(time() + 60);
    string originalData =
        snapshot["trader"]["vehicles"][0]["item data"];
    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    object vehicle = restoreVehicleRecordForTest(
        result["data"]["trader"]["vehicles"][0]);

    ExpectTrue(result["success"]);
    ExpectFalse(result["changed"]);
    ExpectEq(originalData,
        result["data"]["trader"]["vehicles"][0]["item data"]);
    ExpectTrue(member(vehicle->query("pending construction"),
        "cargo1"));
    ExpectEq("unbuilt cargo", vehicle->getComponents()["cargo1"]);
    destruct(vehicle);
}

/////////////////////////////////////////////////////////////////////////////
void VehicleComponentRecoveryIsBoundedPerOwner()
{
    for (int index = 0; index < 9; index++)
    {
        object vehicle = Player->addVehicle("wagon",
            "eledhel trading post");
        vehicle->initializeVehicle(
            getService("vehicle")->queryVehicleBlueprint("wagon"));
        vehicle->set("pending construction", ([
            "cargo1": ([
                "component": "wagon cargo bed",
                "construction completion": time() - 1
            ]),
            "cargo2": ([
                "component": "wagon cargo bed",
                "construction completion": time() - 1
            ])
        ]));
    }

    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(playerSnapshot(),
            getService("environment")->worldMinute());
    int pendingComponents = 0;
    foreach (mapping record in result["data"]["trader"]["vehicles"])
    {
        object vehicle = restoreVehicleRecordForTest(record);
        pendingComponents +=
            sizeof(vehicle->query("pending construction"));
        destruct(vehicle);
    }

    ExpectTrue(result["success"]);
    ExpectEq(16, result["processed"]);
    ExpectEq(2, pendingComponents);
}

/////////////////////////////////////////////////////////////////////////////
void InvalidDueVehicleComponentDoesNotCommitPartialSnapshot()
{
    mapping snapshot = pendingVehicleComponentSnapshot(time() - 1);
    object vehicle = restoreVehicleRecordForTest(
        snapshot["trader"]["vehicles"][0]);
    mapping pending = vehicle->query("pending construction");
    pending["cargo2"] = pending["cargo1"] + ([]);
    pending["cargo1"]["component"] = "nonexistent component";
    vehicle->set("pending construction", pending);
    snapshot["trader"]["vehicles"][0]["item data"] = vehicle->query("all");
    destruct(vehicle);
    string originalData = snapshot["trader"]["vehicles"][0]["item data"];
    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectFalse(result["success"]);
    ExpectEq(originalData,
        snapshot["trader"]["vehicles"][0]["item data"]);
    ExpectEq(originalData,
        result["data"]["trader"]["vehicles"][0]["item data"]);
    ExpectEq(0, result["processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void InvalidVehicleSnapshotIsReportedWithoutMutation()
{
    mapping snapshot = playerSnapshot();
    snapshot["trader"]["vehicles"] = ({ ([ "id": "invalid-vehicle" ]) });
    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectFalse(result["success"]);
    ExpectTrue(sizeof(result["error"]) > 0);
    ExpectEq("invalid-vehicle",
        snapshot["trader"]["vehicles"][0]["id"]);
    ExpectEq(0, result["processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void GlobalMarketSchedulePassIsBounded()
{
    string *items = ({});
    for (int item = 0; item < 65; item++)
    {
        items += ({ sprintf("commodity-%d", item) });
    }
    SchedulePort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    SchedulePort->setScheduledMarketItemsForTest(items);

    int processed = getService("dueWork")->
        processLocalMarketSchedulesForTesting(({ SchedulePort }), time());

    ExpectEq(64, processed,
        "A global pass processes no more than its configured market limit");
    int advanced = 0;
    foreach (string commodity in items)
    {
        advanced += SchedulePort->scheduledMarketAdvancesForTest(commodity);
    }
    ExpectEq(processed, advanced,
        "The pass advances exactly the scheduled markets it reports");
}

/////////////////////////////////////////////////////////////////////////////
void DomainProductionUsesFiniteStockCapacityAndBoundedCatchup()
{
    object service = getService("dueWork");
    int now = time();
    mapping facility = ([
        "last processed": now - 20 * 3600,
        "cycle seconds": 3600,
        "source remaining": 5,
        "stock": 0,
        "capacity": 24,
        "output per cycle": 2
    ]);
    mapping site = ([
        "last processed": now - 20 * 3600,
        "source remaining": 100,
        "quantity per hour": 3,
        "stock": 0,
        "capacity": 100
    ]);

    ExpectEq(5, service->processDomainFacilityWorkOrder(facility, now, 1));
    ExpectEq(0, facility["source remaining"]);
    ExpectEq(10, facility["stock"]);
    ExpectFalse(service->domainFacilityWorkOrderHasBacklog(facility, now, 1));
    ExpectFalse(service->domainFacilityWorkOrderHasBacklog(facility, now, 0));
    ExpectEq(0, service->processDomainFacilityWorkOrder(facility, now, 1));

    ExpectEq(24, service->processDomainResourceSiteWorkOrder(site, now, 1));
    ExpectEq(8 * 3600, site["last processed"] - (now - 20 * 3600));
    ExpectEq(76, site["source remaining"]);
    ExpectEq(24, site["stock"]);
    ExpectTrue(service->domainResourceSiteWorkOrderHasBacklog(
        site, now, 1));
    ExpectFalse(service->domainResourceSiteWorkOrderHasBacklog(
        site, now, 0));
}

/////////////////////////////////////////////////////////////////////////////
void OfflineMiningCompanyProductionIsBoundedCappedAndReplaySafe()
{
    Player->seedDomainUpgradeForTest("eledhel trading post", "trading",
        "mining company");
    object service = getService("dueWork");
    service->reconcileDomainProductionForPlayer(Player, 0);

    object miner = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Mine Worker",
        "type": "miner",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Mine Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object domainService = getService("domain");
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", miner->rosterId()));
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", foreman->rosterId()));

    int now = time();
    ExpectTrue(Player->setDomainFacilityProductionTimeForTest(
        "eledhel trading post", now - 20 * 3600));
    mapping snapshot = playerSnapshot();
    mapping first = service->processDueWorkSnapshotForTesting(snapshot,
        getService("environment")->worldMinute());
    mapping replay = service->processDueWorkSnapshotForTesting(first["data"],
        getService("environment")->worldMinute());
    mapping firstOrder = first["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    mapping replayOrder = replay["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];

    ExpectTrue(first["success"]);
    ExpectEq(8, first["processed"],
        "Offline production catches up at most eight cycles per pass");
    ExpectEq(16, firstOrder["stock"]);
    ExpectEq(4, firstOrder["source remaining"]);
    ExpectTrue(replay["success"]);
    ExpectEq(4, replay["processed"],
        "A later pass advances only the remaining due production");
    ExpectEq(24, replayOrder["stock"]);
    ExpectEq(0, replayOrder["source remaining"]);

    mapping completedReplay = service->processDueWorkSnapshotForTesting(
        replay["data"], getService("environment")->worldMinute());
    mapping completedOrder = completedReplay["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    ExpectTrue(completedReplay["success"]);
    ExpectFalse(completedReplay["changed"]);
    ExpectEq(0, completedReplay["processed"]);
    ExpectEq(replayOrder["stock"], completedOrder["stock"],
        "Replaying completed production does not duplicate output");

    mapping cappedSnapshot = deep_copy(snapshot);
    mapping cappedOrder = cappedSnapshot["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    cappedOrder["stock"] = 20;
    mapping capped = service->processDueWorkSnapshotForTesting(
        cappedSnapshot, getService("environment")->worldMinute());
    mapping cappedResult = capped["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];

    ExpectTrue(capped["success"]);
    ExpectEq(2, capped["processed"]);
    ExpectEq(24, cappedResult["stock"],
        "Offline production never exceeds the facility stock capacity");
    ExpectEq(10, cappedResult["source remaining"]);
}

/////////////////////////////////////////////////////////////////////////////
void MiningCompanyWorkOrderInitializationIsIdempotent()
{
    int completedAt = time() - 60;
    mapping holding = ([
        "upgrades": ([
            "mine": ([
                "name": "mining company",
                "construction completion": completedAt
            ])
        ])
    ]);
    mapping holdings = ([ "eledhel trading post": holding ]);
    object service = getService("dueWork");

    ExpectEq(1, service->initializeDomainFacilityWorkOrders(holdings,
        time()));
    mapping workOrder =
        holding["facility work orders"]["mining company"];
    ExpectEq(completedAt, workOrder["last processed"]);
    ExpectEq(12, workOrder["source remaining"]);
    ExpectEq(24, workOrder["capacity"]);
    ExpectEq(0, service->initializeDomainFacilityWorkOrders(holdings,
        time()));
    ExpectEq(completedAt,
        holding["facility work orders"]["mining company"]["last processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void DueAndNotDueTravelWorkIsDistinguished()
{
    int worldMinute = getService("environment")->worldMinute();
    mapping snapshot = departedJourney(worldMinute + 20);
    mapping notDue = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, worldMinute);

    ExpectTrue(notDue["success"]);
    ExpectFalse(notDue["changed"]);
    ExpectEq("departed",
        notDue["data"]["trader"]["company"]["journey"]["status"]);

    destruct(Player);
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("duework%d%d", time(), random(1000000000)));
    Player->addPlayerHolding("eledhel trading post");
    Player->initializeTrader();
    Player->setCurrentLocation("Eledhel");
    snapshot = departedJourney(worldMinute);
    mapping due = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, worldMinute);

    ExpectTrue(due["success"]);
    ExpectTrue(due["changed"]);
    ExpectEq("ready",
        due["data"]["trader"]["company"]["journey"]["status"]);
    ExpectEq("journey-ready:" +
        due["data"]["trader"]["company"]["journey"]["request id"],
        due["data"]["trader"]["company"]["journey"]
            ["arrival ready receipt"]);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDomainProjectCompletionReleasesSavedWorkersOnce()
{
    object worker = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Construction Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string element = "storehouse";
    string reference = "eledhel trading post:" + element + ":offline";
    worker->assignDuty("pending project", reference);

    mapping snapshot = playerSnapshot();
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        ([ element: ([
            "construction started": time() - 600,
            "construction completion": time() - 1,
            "assignment reference": reference,
            "assigned workers": ([
                "stonemason": ([
                    worker->rosterId(): ([
                        "worker id": worker->rosterId()
                    ])
                ])
            ])
        ]) ]);

    mapping first = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    mapping replay = getService("dueWork")->
        processDueWorkSnapshotForTesting(first["data"],
            getService("environment")->worldMinute());
    Recovered = clone_object("/lib/tests/support/services/mockPlayer.c");
    Recovered->addPlayerHolding("eledhel trading post");
    Recovered->restoreDomainsForTest(first["data"]);

    ExpectTrue(first["success"]);
    ExpectTrue(first["changed"]);
    ExpectEq(1, first["processed"]);
    ExpectFalse(member(first["data"]["holdings"]
        ["eledhel trading post"]["pending projects"], element));
    ExpectTrue(member(first["data"]["holdings"]
        ["eledhel trading post"]["upgrades"], element));
    ExpectEq("idle",
        Recovered->getHenchmanById(worker->rosterId())->activity());
    ExpectEq("pending project", worker->activity());
    ExpectTrue(replay["success"]);
    ExpectFalse(replay["changed"]);
    ExpectEq(0, replay["processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void NotDueDomainProjectRemainsPendingOffline()
{
    mapping snapshot = playerSnapshot();
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        ([ "storehouse": ([
            "construction started": time(),
            "construction completion": time() + 60
        ]) ]);

    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectTrue(result["success"]);
    ExpectFalse(result["changed"]);
    ExpectEq(0, result["processed"]);
    ExpectTrue(member(result["data"]["holdings"]
        ["eledhel trading post"]["pending projects"], "storehouse"));
    ExpectFalse(member(result["data"]["holdings"]
        ["eledhel trading post"]["upgrades"], "storehouse"));
}

/////////////////////////////////////////////////////////////////////////////
void InvalidSavedProjectWorkerPreventsOfflinePromotion()
{
    object worker = Player->addHenchman("eledhel trading post", ([
        "name": "Reserved Construction Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    worker->assignDuty("vehicle crew", "another operation");

    mapping snapshot = playerSnapshot();
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        ([ "storehouse": ([
            "construction started": time() - 600,
            "construction completion": time() - 1,
            "assignment reference": "project:offline",
            "assigned workers": ([
                "stonemason": ([
                    worker->rosterId(): ([
                        "worker id": worker->rosterId()
                    ])
                ])
            ])
        ]) ]);

    mapping interrupted = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectFalse(interrupted["success"]);
    ExpectTrue(member(interrupted["data"]["holdings"]
        ["eledhel trading post"]["pending projects"], "storehouse"));
    ExpectFalse(member(interrupted["data"]["holdings"]
        ["eledhel trading post"]["upgrades"], "storehouse"));
    ExpectEq("vehicle crew", worker->activity());
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDomainProjectCompletionIsBoundedPerOwner()
{
    mapping snapshot = playerSnapshot();
    mapping projects = ([]);
    for (int index = 0; index < 33; index++)
    {
        string element = sprintf("project-%02d", index);
        projects[element] = ([
            "construction started": time() - 600,
            "construction completion": time() - 1
        ]);
    }
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        projects;

    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectTrue(result["success"]);
    ExpectEq(32, result["processed"]);
    ExpectEq(1, sizeof(result["data"]["holdings"]
        ["eledhel trading post"]["pending projects"]));
}

/////////////////////////////////////////////////////////////////////////////
void HullCompletionStagesDeliveryAndWorkerReleaseIdempotently()
{
    object worker = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Hull Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string requestId = "offline-hull-retry";
    string reference = "hull construction:" + requestId;
    worker->assignDuty("hull construction", reference);

    mapping snapshot = playerSnapshot();
    snapshot["trader"]["company"]["hull projects"][requestId] = ([
        "request id": requestId,
        "blueprint": "handcart",
        "location": "eledhel trading post",
        "status": "in progress",
        "construction started": time() - 600,
        "construction completion": time() - 1,
        "assignment reference": reference,
        "assigned workers": ([
            "carpenter": ({ worker->rosterId() })
        ])
    ]);

    mapping first = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    mapping retry = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectTrue(first["success"]);
    ExpectEq("complete",
        first["data"]["trader"]["company"]["hull projects"][requestId]
            ["status"]);
    ExpectEq("hull-complete:" + requestId,
        first["data"]["trader"]["company"]["hull projects"][requestId]
            ["completion receipt"]);
    ExpectEq(1, sizeof(first["data"]["trader"]["vehicles"]));
    ExpectEq(first["data"]["trader"]["vehicles"][0]["id"],
        retry["data"]["trader"]["company"]["hull completion receipts"]
            ["hull-complete:" + requestId]);

    Recovered = clone_object("/lib/tests/support/services/mockPlayer.c");
    Recovered->addPlayerHolding("eledhel trading post");
    Recovered->restoreDomainsForTest(first["data"]);
    Recovered->restoreTraderForTest(([
        "trader": first["data"]["trader"]
    ]));
    ExpectEq("idle",
        Recovered->getHenchmanById(worker->rosterId())->activity());
    ExpectEq(1, sizeof(Recovered->getVehiclesAtLocation(
        "eledhel trading post")));
}

/////////////////////////////////////////////////////////////////////////////
void InvalidReservationDoesNotPartiallyDeliverHull()
{
    object worker = Player->addHenchman("eledhel trading post", ([
        "name": "Reserved Hull Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string requestId = "offline-hull-interrupted";
    worker->assignDuty("vehicle crew", "another operation");

    mapping snapshot = playerSnapshot();
    snapshot["trader"]["company"]["hull projects"][requestId] = ([
        "request id": requestId,
        "blueprint": "handcart",
        "location": "eledhel trading post",
        "status": "in progress",
        "construction started": time() - 600,
        "construction completion": time() - 1,
        "assignment reference": "hull construction:" + requestId,
        "assigned workers": ([
            "carpenter": ({ worker->rosterId() })
        ])
    ]);

    mapping interrupted = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectFalse(interrupted["success"]);
    ExpectEq("in progress",
        interrupted["data"]["trader"]["company"]["hull projects"][requestId]
            ["status"]);
    ExpectEq(0, sizeof(interrupted["data"]["trader"]["vehicles"]));
    ExpectEq("vehicle crew", worker->activity());
}

/////////////////////////////////////////////////////////////////////////////
void ReadyJourneyUsesNormalAuthoredMovementAfterRestore()
{
    string anchor = "";
    OriginPort = load_object(
        "/lib/modules/domains/trading/ports/eledhel.c");
    DestinationPort = load_object(
        "/lib/modules/domains/trading/ports/ethyl-tirath.c");
    anchor = DestinationPort->getPortAnchor();
    move_object(Player, OriginPort);

    object vehicle = Player->addVehicle("caravel", "Eledhel");
    vehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("caravel"));
    mapping routeInfo = ([
        "type": "maritime",
        "days": 0,
        "danger": 0,
        "destination anchor": anchor
    ]);
    string requestId = sprintf("due-reconnect-%d-%d", time(),
        random(1000000000));
    ExpectTrue(getService("travel")->beginJourney(Player, requestId,
        "Eledhel",
        "Ethyl-Tirath", routeInfo, 0, vehicle, ([])));

    mapping snapshot = playerSnapshot();
    mapping due = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    ExpectTrue(due["success"]);
    ExpectEq("ready",
        due["data"]["trader"]["company"]["journey"]["status"]);

    Player->restoreTraderForTest(([
        "trader": due["data"]["trader"]
    ]));
    Player->addCommands();
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    Selector->setPendingJourney(
        getService("travel")->getPendingJourney(Player));
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
    Selector->initiateSelector(Player);
    command("1", Player);

    ExpectEq(DestinationPort, environment(Player));
    ExpectEq("Ethyl-Tirath", Player->getCurrentLocation());
    ExpectEq(0, sizeof(getService("travel")->getPendingJourney(Player)));
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    if (objectp(Recovered))
    {
        destruct(Recovered);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(SchedulePort))
    {
        destruct(SchedulePort);
    }
}
