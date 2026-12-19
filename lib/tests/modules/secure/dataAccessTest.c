//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object DataAccess;
object DueWorkRunner;
object Database;

/////////////////////////////////////////////////////////////////////////////
private mapping SetupDomain()
{
    return ([
        "domains":([
            "argalach castle":([
                "keep":([
                    "name": "stone keep",
                    "construction start": 1,
                    "construction completion": 5,
                    "construction time left": 4,
                    "components": ([
                        "main stone keep":([
                            "name": "Large Square Stone Keep",
                            "maximum structure": 500,
                            "current structure": 500,
                            "time until repaired": 0,
                            "materials": ([ 
                                "metal": "iron",
                                "stone" : "limestone",
                                "textile" : "linen",
                                "wood" : "pine",
                            ]),
                            "henchmen": ([
                                "2 - Lana the Lascivious": ([
                                    "id": 2,
                                    "originating location": 3,
                                    "name": "Lana the Lascivious",
                                    "age": 21,
                                    "gender": 1,
                                    "race": "maegenstryd",
                                    "current location": "/some/path/to/room.c",
                                    "activity": "leading troops",
                                    "unit id": 3,
                                    "persona": "swordsman",
                                    "level": 6,
                                    "experience": 222,
                                    "opinion": 94,
                                    "opinion type": "romance",
                                    "skills": ([
                                        "diplomacy": 10,
                                        "long sword": 16,
                                        "metal crafting": 12,
                                    ]),
                                    "traits": ({
                                        "/lib/instances/traits/domains/apprentice-blacksmith.c",
                                        "/lib/instances/traits/personality/lascivious.c"
                                    })
                                ]),
                                "3 - Tantor the Unclean": ([
                                    "id": 3,
                                    "originating location": 3,
                                    "name": "Tantor the Unclean",
                                    "age": 26,
                                    "gender": 1,
                                    "race": "maegenstryd",
                                    "current location": "/some/path/to/room.c",
                                    "activity": "building",
                                    "persona": "swordsman",
                                    "level": 16,
                                    "experience": 992,
                                    "opinion": 86,
                                    "opinion type": "friendly",
                                    "skills": ([
                                        "engineering": 10,
                                        "long sword": 16,
                                        "metal crafting": 12,
                                        "stonemasonry": 14,
                                    ]),
                                    "traits": ({
                                        "/lib/instances/traits/domains/journeyman-stonemason.c",
                                        "/lib/instances/traits/personality/boorish.c"
                                    })
                                ]),
                            ]),
                            "units": ([
                                "3 - Weasel Brigade":([
                                    "id": 3,
                                    "type": "archer",
                                    "name": "Weasel Brigade",
                                    "morale": 1,
                                    "unit capacity": 50,
                                    "current unit size": 46,
                                    "movement": 3,
                                    "skill": 1,
                                    "current location": "/path/to/nowhere.c",
                                    "leader ID": 2,
                                    "traits": ({ "magic armor", "afraid" })
                                ])
                            ]),
                        ]),
                        "central stone tower": ([
                            "name": "Stone Bergfriede",
                            "maximum structure": 400,
                            "current structure": 400,
                            "time until repaired": 0,
                            "materials": ([ 
                                "metal": "bronze",
                                "stone" : "granite",
                                "textile" : "silk",
                                "wood" : "oak",
                            ]),
                            "henchmen": ([
                            ]),
                            "units": ([
                            ]),
                        ]),
                        "stone battlement": ([
                            "name": "Enbrasured Stone Parapet",
                            "maximum structure": 200,
                            "current structure": 200,
                            "time until repaired": 0,
                            "materials": ([ 
                                "metal": "iron",
                                "stone" : "limestone",
                                "textile" : "linen",
                                "wood" : "pine",
                            ]),
                            "henchmen": ([
                                "1 - Vaire the Vole-Hearted": ([
                                    "id": 1,
                                    "originating location": 1,
                                    "name": "Vaire the Vole-Hearted",
                                    "age": 22,
                                    "gender": 2,
                                    "race": "high elf",
                                    "current location": "/some/path/to/room.c",
                                    "activity": "building",
                                    "persona": "swordsman",
                                    "level": 16,
                                    "experience": 992,
                                    "opinion": 86,
                                    "opinion type": "romance",
                                    "skills": ([
                                        "long sword": 16,
                                        "engineering": 10,
                                        "metal crafting": 12,
                                        "stonemasonry": 14,
                                    ]),
                                    "traits": ({
                                        "/lib/instances/traits/personality/insecure.c",
                                        "/lib/instances/traits/personality/coward.c"
                                    })
                                ]),
                            ]),
                            "units": ([
                                "1 - Llama Brigade":([
                                    "id": 1,
                                    "type": "swordsman",
                                    "name": "Llama Brigade",
                                    "morale": 5,
                                    "unit capacity": 75,
                                    "current unit size": 62,
                                    "movement": 4,
                                    "skill": 3,
                                    "current location": "/path/to/nowhere.c",
                                    "led by owner": 1
                                ]),
                                "2 - Grebe Brigade":([
                                    "id": 2,
                                    "type": "axeman",
                                    "name": "Grebe Brigade",
                                    "morale": 4,
                                    "unit capacity": 25,
                                    "current unit size": 22,
                                    "movement": 5,
                                    "skill": 5,
                                    "current location": "/path/to/nowhere.c"
                                ]),
                            ]),
                        ]),
                    ]),
                ]),
            ]),
        ]),
    ]);
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "SetupDomain", "makeTradingPlayer",
        "disposeTradingPlayer", "tradingPlayerData",
        "emptyTraderPlayerData", "dueWorkTestBaseline",
        "seedDueWorkTestSite", "seedDueWorkTestHullAndJourney",
        "createDueWorkTestSnapshot",
        "saveDueWorkTestOwners", "dueWorkBatchContains",
        "dueWorkOwnerSnapshot", "assertDueWorkPrecommitReplay",
        "assertDueWorkTestOwnerState", "assertDueWorkTestWorkerReleased",
        "assertDueWorkTestDomainProjectWorkerReleased",
        "assertDueWorkTestVehicleComponent", "restoreDueWorkTestOwners" });

    setRestoreCaller(this_object());
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database.PrepDatabase();

    object dataAccess = 
        clone_object("/lib/modules/secure/dataServices/authenticationDataService.c");
    dataAccess.saveUser("maeglin", "maeglin", "127.0.0.1");
    dataAccess.saveUser("gorthaur", "gorthaur", "127.0.0.1");
    dataAccess.saveUser("earl", "earl", "127.0.0.1");
    destruct(dataAccess);

    dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    dataAccess.savePlayerData(Database.GetWizardOfLevel("owner", "maeglin"));
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(DueWorkRunner))
    {
        destruct(DueWorkRunner);
    }
    destruct(DataAccess);
}

/////////////////////////////////////////////////////////////////////////////
private mapping dueWorkTestBaseline(string name)
{
    mapping baseline = name == "gorthaur" ?
        Database.Gorthaur() :
        Database.GetWizardOfLevel("owner", name);
    baseline["holdings"] = ([]);
    baseline["henchmen"] = ([]);
    DataAccess->savePlayerData(baseline);
    return DataAccess->getPlayerData(name);
}

/////////////////////////////////////////////////////////////////////////////
private void seedDueWorkTestSite(object owner, string siteIdentity)
{
    object forester = owner->addHenchman("eledhel trading post", ([
        "name": "Restart Test Forester",
        "type": "forester",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = owner->addHenchman("eledhel trading post", ([
        "name": "Restart Test Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    forester->assignDuty("harvest site", "resource site:" + siteIdentity);
    foreman->assignDuty("harvest site", "resource site:" + siteIdentity);
    owner->seedDomainResourceSiteWorkOrderForTest("eledhel trading post",
        siteIdentity, ([
            "version": 1,
            "site identity": siteIdentity,
            "site key": "restart-test-coppice",
            "resource id": "restart-test-wood",
            "resource name": "wood",
            "product": "/lib/instances/items/materials/wood/ash.c",
            "worker role": "forester",
            "source total": 20,
            "source remaining": 20,
            "quantity per hour": 1,
            "stock": 0,
            "capacity": 30,
            "last processed": time() - 20 * 3600,
            "tool requirement configured": 1,
            "assigned workers": ([
                "forester": forester->rosterId(),
                "foreman": foreman->rosterId()
            ])
        ]));
}

/////////////////////////////////////////////////////////////////////////////
private void seedDueWorkTestHullAndJourney(mapping snapshot,
    string requestId, object carpenter)
{
    string reference = "hull construction:" + requestId;
    mapping company = snapshot["trader"]["company"];
    company["hull projects"][requestId] = ([
        "request id": requestId,
        "blueprint": "handcart",
        "location": "eledhel trading post",
        "status": "in progress",
        "construction started": time() - 600,
        "construction completion": time() - 1,
        "assignment reference": reference,
        "assigned workers": ([
            "carpenter": ({ carpenter->rosterId() })
        ])
    ]);
    company["journey"] = ([
        "request id": "journey-" + requestId,
        "status": "departed",
        "origin": "Eledhel",
        "destination": "Ethyl-Tirath",
        "route info": ([ "type": "maritime", "days": 0, "danger": 0 ]),
        "travel cost": 0,
        "vehicle id": "vehicle-0",
        "arrival minute": getService("environment")->worldMinute(),
        "event data": ([])
    ]);
    snapshot["trader"]["company"] = company;
}

/////////////////////////////////////////////////////////////////////////////
private void assertDueWorkTestVehicleComponent(mixed *vehicles)
{
    if (pointerp(vehicles) && sizeof(vehicles) && mappingp(vehicles[0]))
    {
        mapping record = vehicles[0];
        object vehicle = clone_object("/lib/items/vehicle.c");
        vehicle->set("all", record["item data"]);
        vehicle->set("current structure", record["current structure"]);
        ExpectEq("wagon cargo bed", vehicle->getComponents()["cargo1"]);
        ExpectEq("oak",
            vehicle->getComponentMaterials("cargo1")["wood"]);
        ExpectEq(0, sizeof(vehicle->query("pending construction")));
        destruct(vehicle);
    }
    else
    {
        ExpectTrue(0, "Due vehicle component record must be persisted.");
    }
}

/////////////////////////////////////////////////////////////////////////////
private mapping createDueWorkTestSnapshot(string name, string requestId,
    string siteIdentity)
{
    object owner = clone_object("/lib/tests/support/services/mockPlayer.c");
    owner->Name(sprintf("dueworkrestart%d%d", time(),
        random(1000000000)));
    owner->addPlayerHolding("eledhel trading post");
    owner->initializeTrader();
    object vehicle = owner->addVehicle("wagon", "eledhel trading post");
    vehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("wagon"));
    vehicle->set("pending construction", ([
        "cargo1": ([
            "component": "wagon cargo bed",
            "construction started": time() - 600,
            "construction completion": time() - 1,
            "materials": ([ "wood": "oak" ])
        ])
    ]));
    seedDueWorkTestSite(owner, siteIdentity);
    object carpenter = owner->addHenchman("eledhel trading post", ([
        "name": "Restart Test Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object mason = owner->addHenchman("eledhel trading post", ([
        "name": "Restart Test Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string reference = "hull construction:" + requestId;
    carpenter->assignDuty("hull construction", reference);
    string projectReference = "domain project:" + requestId;
    mason->assignDuty("pending project", projectReference);

    mapping snapshot = dueWorkTestBaseline(name);
    mapping domains = owner->snapshotDomainsForTest();
    mapping trader = owner->snapshotTraderForTest()["trader"];
    snapshot["holdings"] = domains["holdings"];
    snapshot["henchmen"] = domains["henchmen"];
    snapshot["trader"] = trader;
    seedDueWorkTestHullAndJourney(snapshot, requestId, carpenter);
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        ([ "storehouse": ([
            "construction started": time() - 600,
            "construction completion": time() - 1,
            "assignment reference": projectReference,
            "assigned workers": ([
                "stonemason": ([
                    mason->rosterId(): ([
                        "worker id": mason->rosterId()
                    ])
                ])
            ])
        ]) ]);
    destruct(owner);
    return snapshot;
}

/////////////////////////////////////////////////////////////////////////////
private void saveDueWorkTestOwners(string *owners)
{
    foreach (string name in owners)
    {
        string requestId = sprintf("restart-%s-%d-%d", name, time(),
            random(1000000000));
        string siteIdentity = sprintf(
            "/areas/due-work-restart-test/region.c|%s|coppice|wood",
            name);
        DataAccess->savePlayerData(createDueWorkTestSnapshot(name,
            requestId, siteIdentity));
    }
}

/////////////////////////////////////////////////////////////////////////////
private int dueWorkBatchContains(mixed *batch, string name)
{
    int ret = 0;
    foreach (mapping owner in batch)
    {
        ret ||= lower_case(owner["name"]) == lower_case(name);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping dueWorkOwnerSnapshot(mixed *batch, string name)
{
    mapping ret = ([]);
    foreach (mapping owner in batch)
    {
        if (lower_case(owner["name"]) == lower_case(name))
        {
            ret = owner;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void assertDueWorkTestDomainProjectWorkerReleased(mapping data)
{
    mapping project = data["holdings"]["eledhel trading post"]
        ["upgrades"]["storehouse"];
    string workerId = m_indices(project["assigned workers"]
        ["stonemason"])[0];
    object recovered = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    recovered->addPlayerHolding("eledhel trading post");
    recovered->restoreDomainsForTest(data);
    ExpectEq("idle",
        recovered->getHenchmanById(workerId)->activity());
    destruct(recovered);
}

/////////////////////////////////////////////////////////////////////////////
private void assertDueWorkPrecommitReplay(mixed *batch, string name)
{
    mapping snapshot = dueWorkOwnerSnapshot(batch, name);
    int worldMinute = getService("environment")->worldMinute();
    mapping first = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot, worldMinute);
    mapping replay = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot, worldMinute);
    string siteIdentity = m_indices(snapshot["holdings"]
        ["eledhel trading post"]["resource site work orders"])[0];
    mapping firstData = first["data"];
    mapping replayData = replay["data"];

    ExpectTrue(first["success"]);
    ExpectTrue(replay["success"]);
    ExpectTrue(member(firstData["holdings"]["eledhel trading post"]
        ["upgrades"], "storehouse"));
    ExpectFalse(member(firstData["holdings"]["eledhel trading post"]
        ["pending projects"], "storehouse"));
    ExpectTrue(member(replayData["holdings"]["eledhel trading post"]
        ["upgrades"], "storehouse"));
    assertDueWorkTestDomainProjectWorkerReleased(firstData);
    assertDueWorkTestDomainProjectWorkerReleased(replayData);
    ExpectEq(firstData["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["stock"],
        replayData["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["stock"]);
    assertDueWorkTestVehicleComponent(firstData["trader"]["vehicles"]);
    assertDueWorkTestVehicleComponent(replayData["trader"]["vehicles"]);
    ExpectEq(2, sizeof(firstData["trader"]["vehicles"]));
    ExpectEq(2, sizeof(replayData["trader"]["vehicles"]));
    ExpectEq(1, sizeof(firstData["trader"]["company"]
        ["hull completion receipts"]));
    ExpectEq(1, sizeof(replayData["trader"]["company"]
        ["hull completion receipts"]));
    ExpectEq(firstData["trader"]["company"]["journey"]
        ["arrival ready receipt"],
        replayData["trader"]["company"]["journey"]
        ["arrival ready receipt"]);
    mapping persisted = DataAccess->getPlayerData(name);
    ExpectEq(0, persisted["holdings"]
        ["eledhel trading post"]["resource site work orders"]
        [siteIdentity]["stock"]);
    ExpectEq("in progress", persisted["trader"]["company"]
        ["hull projects"][m_indices(persisted["trader"]["company"]
            ["hull projects"])[0]]["status"]);
    ExpectEq("departed",
        persisted["trader"]["company"]["journey"]["status"]);
    ExpectTrue(member(persisted["holdings"]["eledhel trading post"]
        ["pending projects"], "storehouse"));
    ExpectFalse(member(persisted["holdings"]["eledhel trading post"]
        ["upgrades"], "storehouse"));
}

/////////////////////////////////////////////////////////////////////////////
private void assertDueWorkTestWorkerReleased(mapping data)
{
    string requestId = m_indices(
        data["trader"]["company"]["hull projects"])[0];
    string workerId = data["trader"]["company"]["hull projects"]
        [requestId]["assigned workers"]["carpenter"][0];
    object recovered = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    recovered->addPlayerHolding("eledhel trading post");
    recovered->restoreDomainsForTest(data);
    ExpectEq("idle",
        recovered->getHenchmanById(workerId)->activity());
    destruct(recovered);
}

/////////////////////////////////////////////////////////////////////////////
private void assertDueWorkTestOwnerState(string name, int expectedStock,
    int completed, int startingRevision, int commits)
{
    mapping data = DataAccess->getPlayerData(name);
    mapping order = data["holdings"]["eledhel trading post"]
        ["resource site work orders"][sprintf(
            "/areas/due-work-restart-test/region.c|%s|coppice|wood", name)];
    mapping company = data["trader"]["company"];
    string requestId = m_indices(company["hull projects"])[0];

    ExpectEq(startingRevision + commits,
        to_int(data["runtime domain revision"]));
    ExpectEq(expectedStock, order["stock"]);
    ExpectEq(20 - expectedStock, order["source remaining"]);
    ExpectEq(completed ? "complete" : "in progress",
        company["hull projects"][requestId]["status"]);
    ExpectEq(completed ? 2 : 1, sizeof(data["trader"]["vehicles"]));
    ExpectEq(completed ? "ready" : "departed",
        company["journey"]["status"]);
    mapping holding = data["holdings"]["eledhel trading post"];
    ExpectEq(commits > 0, member(holding["upgrades"], "storehouse"));
    ExpectEq(commits == 0,
        member(holding["pending projects"], "storehouse"));
    if (completed)
    {
        ExpectEq("hull-complete:" + requestId,
            company["hull projects"][requestId]["completion receipt"]);
        ExpectEq(1, sizeof(company["hull completion receipts"]));
        ExpectEq("journey-ready:journey-" + requestId,
            company["journey"]["arrival ready receipt"]);
        assertDueWorkTestWorkerReleased(data);
        assertDueWorkTestDomainProjectWorkerReleased(data);
        assertDueWorkTestVehicleComponent(data["trader"]["vehicles"]);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void restoreDueWorkTestOwners(string *owners)
{
    foreach (string name in owners)
    {
        mapping baseline = name == "gorthaur" ?
            Database.Gorthaur() :
            Database.GetWizardOfLevel("owner", name);
        baseline["holdings"] = ([]);
        baseline["henchmen"] = ([]);
        DataAccess->savePlayerData(baseline);
    }
}

/////////////////////////////////////////////////////////////////////////////
private object makeTradingPlayer()
{
    object player = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    player->initializeTrader();
    if (!getService("trading")->setupStartingChoice(player, 1))
    {
        destruct(player);
        raise_error("Could not initialize trading test player.\n");
    }

    getService("trading")->setFirmName(player,
        "Durable Trading Company");
    player->setCurrentLocation("Eledhel");
    getService("trading")->depositMoney(player, 100);
    player->addCash(25);
    ExpectTrue(getService("warehouse")->leaseWarehouse(player, "Eledhel"));
    getService("warehouse")->storeInWarehouse(player, "grain", 7,
        "Eledhel");
    getService("trading")->addTradingExperience(player, 45);

    object *vehicles = player->getVehicles();
    object vehicle = vehicles[0];
    vehicle->setLocation("Eledhel");
    vehicle->set("components", ([
        "frame": "basic wagon frame",
        "cargo1": "wagon cargo bed",
        "cargo2": "unbuilt cargo"
    ]));
    vehicle->setComponentMaterials("cargo1", ([ "wood": "oak" ]));
    vehicle->addCargo("grain", 3);
    vehicle->assignHenchman("driver", "worker-roster-7");
    vehicle->takeDamage(2);
    player->acceptContract("grain-run", ([
        "source port": "Eledhel",
        "destination port": "Hillgarath",
        "commodity": "grain",
        "quantity": 3,
        "reward": 125,
        "progress": 1
    ]));
    player->assignVehicleToTradeRun("grain-run", vehicle);

    return player;
}

/////////////////////////////////////////////////////////////////////////////
private void disposeTradingPlayer(object player)
{
    if (objectp(player))
    {
        foreach (object vehicle in player->getVehicles())
        {
            if (objectp(vehicle))
            {
                destruct(vehicle);
            }
        }
        destruct(player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private mapping tradingPlayerData(object player)
{
    mapping data = Database.Gorthaur();
    data["holdings"] = ([]);
    data["henchmen"] = ([]);
    data += player->snapshotTraderForTest();
    return data;
}

/////////////////////////////////////////////////////////////////////////////
private mapping emptyTraderPlayerData()
{
    mapping data = Database.Gorthaur();
    data["holdings"] = ([]);
    data["henchmen"] = ([]);
    data["trader"] = ([]);
    return data;
}

/////////////////////////////////////////////////////////////////////////////
void DatabaseVersionIsCorrect()
{
    ExpectEq(DatabaseVersion(), DatabaseVersionFromDatabase());
}

/////////////////////////////////////////////////////////////////////////////
void LongQuestStateHistoryRoundTrips()
{
    string questPath = "/lib/tests/support/quests/fakeQuestItem.c";
    mapping playerData = Database.Gorthaur();
    string stateHistory = "";

    for (int i = 0; i < 80; i++)
    {
        stateHistory += sprintf("completed-domain-step-%d##", i);
    }
    playerData["quests"][questPath]["states completed"] = stateHistory;

    DataAccess->savePlayerData(playerData);
    mapping restored = DataAccess->getPlayerData("gorthaur");
    ExpectEq(stateHistory,
        restored["quests"][questPath]["states completed"],
        "Quest history longer than 256 characters must persist");

    DataAccess->savePlayerData(Database.Gorthaur());
}

/////////////////////////////////////////////////////////////////////////////
void DueWorkOwnerPagingIsBoundedAndOrdered()
{
    mixed *batch = getService("dueWork")->getDueWorkBatchForTesting(
        0, 1000);
    ExpectTrue(pointerp(batch));
    ExpectTrue(sizeof(batch) <= 64);

    int lastId = 0;
    foreach (mapping owner in batch)
    {
        ExpectTrue(owner["player id"] > lastId);
        lastId = owner["player id"];
    }

    if (sizeof(batch))
    {
        mixed *next = getService("dueWork")->getDueWorkBatchForTesting(
            lastId, 64);
        foreach (mapping owner in next)
        {
            ExpectTrue(owner["player id"] > lastId);
            lastId = owner["player id"];
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDueWorkBatchReplaysBoundedProgressWithoutDuplicateEffects()
{
    string *owners = ({ "gorthaur", "earl", "maeglin" });
    string *onlineOwners = ({ "maeglin" });
    mapping startingRevisions = ([]);
    object dueWork = getService("dueWork");
    saveDueWorkTestOwners(owners);

    mixed *batch = dueWork->getDueWorkBatchForTesting(0, 64);
    foreach (string name in owners)
    {
        mapping ownerData = DataAccess->getPlayerData(name);
        ExpectTrue(dueWorkBatchContains(batch, name));
        startingRevisions[name] =
            to_int(ownerData["runtime domain revision"]);
    }
    assertDueWorkPrecommitReplay(batch, "gorthaur");
    assertDueWorkPrecommitReplay(batch, "earl");

    dueWork->runDueWorkBatchForTesting(onlineOwners);
    assertDueWorkTestOwnerState("gorthaur", 8, 1,
        startingRevisions["gorthaur"], 1);
    assertDueWorkTestOwnerState("earl", 8, 1,
        startingRevisions["earl"], 1);
    assertDueWorkTestOwnerState("maeglin", 0, 0,
        startingRevisions["maeglin"], 0);

    dueWork->runDueWorkBatchForTesting(onlineOwners);
    assertDueWorkTestOwnerState("gorthaur", 16, 1,
        startingRevisions["gorthaur"], 2);
    assertDueWorkTestOwnerState("earl", 16, 1,
        startingRevisions["earl"], 2);
    assertDueWorkTestOwnerState("maeglin", 0, 0,
        startingRevisions["maeglin"], 0);

    dueWork->runDueWorkBatchForTesting(onlineOwners);
    assertDueWorkTestOwnerState("gorthaur", 20, 1,
        startingRevisions["gorthaur"], 3);
    assertDueWorkTestOwnerState("earl", 20, 1,
        startingRevisions["earl"], 3);
    assertDueWorkTestOwnerState("maeglin", 0, 0,
        startingRevisions["maeglin"], 0);

    dueWork->runDueWorkBatchForTesting(onlineOwners);
    assertDueWorkTestOwnerState("gorthaur", 20, 1,
        startingRevisions["gorthaur"], 3);
    assertDueWorkTestOwnerState("earl", 20, 1,
        startingRevisions["earl"], 3);
    assertDueWorkTestOwnerState("maeglin", 0, 0,
        startingRevisions["maeglin"], 0);
    restoreDueWorkTestOwners(owners);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDueWorkDoesNotRepeatAfterRunnerRecreation()
{
    string ownerName = "gorthaur";
    string requestId = sprintf("runner-recreate-%d-%d", time(),
        random(1000000000));
    string siteIdentity = sprintf(
        "/areas/due-work-restart-test/region.c|%s|coppice|wood",
        ownerName);
    mapping snapshot = createDueWorkTestSnapshot(ownerName, requestId,
        siteIdentity);
    snapshot["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["last processed"] =
        time();
    DataAccess->savePlayerData(snapshot);
    int startingRevision = to_int(
        DataAccess->getPlayerData(ownerName)["runtime domain revision"]);

    DueWorkRunner = clone_object("/lib/services/dueWorkService.c");
    DueWorkRunner->runDueWorkBatchForTesting(({}));
    destruct(DueWorkRunner);
    DueWorkRunner = 0;

    mapping first = DataAccess->getPlayerData(ownerName);
    assertDueWorkTestOwnerState(ownerName, 0, 1, startingRevision, 1);
    assertDueWorkTestVehicleComponent(first["trader"]["vehicles"]);

    DueWorkRunner = clone_object("/lib/services/dueWorkService.c");
    DueWorkRunner->runDueWorkBatchForTesting(({}));
    destruct(DueWorkRunner);
    DueWorkRunner = 0;

    mapping replay = DataAccess->getPlayerData(ownerName);
    assertDueWorkTestOwnerState(ownerName, 0, 1, startingRevision, 1);
    ExpectEq(first["trader"]["vehicles"][0]["item data"],
        replay["trader"]["vehicles"][0]["item data"]);
    restoreDueWorkTestOwners(({ ownerName }));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerTypeReturnsCorrectWizardValueFromDatabase()
{
    ExpectEq("owner", DataAccess.playerType("maeglin"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerTypeReturnsPlayerWhenNotWizard()
{
    ExpectEq("player", DataAccess.playerType("gorthaur"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerTypeReturnsPlayerWhenNotInDatabase()
{
    ExpectEq("player", DataAccess.playerType("fake player"));
}

/////////////////////////////////////////////////////////////////////////////
void GetPlayerDataReturnsDataFromDatabase()
{
    mapping expected = Database.Gorthaur();
    expected["holdings"] = ([]);
    expected["henchmen"] = ([]);

    DataAccess.savePlayerData(expected);
    mapping result = DataAccess.getPlayerData("gorthaur");

    // whenCreated uses "now()" and it's not feasible (without adding a test-only hack)
    // to add a static, testable value. For now, simply test its existance and
    // remove it before testing the rest of the mapping. Same for LastLogin.
    ExpectTrue(member(result, "whenCreated"));
    ExpectTrue(member(result, "LastLogin"));
    m_delete(result, "whenCreated");
    m_delete(result, "LastLogin");
    m_delete(expected, "experiences");
    m_delete(result, "experiences");
    m_delete(result, "experiences persisted");
    expected["runtime domain revision"] =
        result["runtime domain revision"];

    ExpectEq(expected, result);
}

/////////////////////////////////////////////////////////////////////////////
void SavedTemporaryTraitsAreReplacedAndCleared()
{
    mapping data = Database.Gorthaur();
    DataAccess.savePlayerData(data);
    data["temporaryTraits"] = "/guilds/monk/mana-shield/ward-trait.c";
    DataAccess.savePlayerData(data);
    mapping restored = DataAccess.getPlayerData("gorthaur");
    ExpectEq(data["temporaryTraits"], restored["temporaryTraits"]);
    data["temporaryTraits"] = "";
    DataAccess.savePlayerData(data);
    restored = DataAccess.getPlayerData("gorthaur");
    ExpectEq("", restored["temporaryTraits"]);
    DataAccess.savePlayerData(Database.Gorthaur());
}

/////////////////////////////////////////////////////////////////////////////
void GetPlayerDataForGuestReturnsSimpleMap()
{
    mapping expected = ([ 
        "name": "guest", 
        "is guest": 1,
        "location": StartLocation() ]);

    mapping result = DataAccess.getPlayerData("guest");

    ExpectEq(expected, result);
}

/////////////////////////////////////////////////////////////////////////////
void GetPlayerDataForWizardReturnsDataFromDatabase()
{
    mapping expected = Database.GetWizardOfLevel("creator");
    expected["holdings"] = ([]);
    expected["henchmen"] = ([]);

    DataAccess.savePlayerData(expected);
    mapping result = DataAccess.getPlayerData("earl");

    // whenCreated uses "now()" and it's not feasible (without adding a test-only hack)
    // to add a static, testable value. For now, simply test its existance and
    // remove it before testing the rest of the mapping. Same for LastLogin.
    ExpectTrue(member(result, "whenCreated"));
    ExpectTrue(member(result, "LastLogin"));
    m_delete(result, "whenCreated");
    m_delete(result, "LastLogin");
    m_delete(expected, "experiences");
    m_delete(result, "experiences");
    m_delete(result, "experiences persisted");
    expected["runtime domain revision"] =
        result["runtime domain revision"];

    ExpectEq(expected, result);
}

/////////////////////////////////////////////////////////////////////////////
void CanSaveDataMultipleTimes()
{
    DataAccess.savePlayerData(Database.Gorthaur());
    mapping result = DataAccess.getPlayerData("gorthaur");
    ExpectEq(100, result["hitPoints"]);

    result["hitPoints"] = 120;
    DataAccess.savePlayerData(result);

    result = DataAccess.getPlayerData("gorthaur");
    ExpectEq(120, result["hitPoints"]);
}

/////////////////////////////////////////////////////////////////////////////
void RuntimeDomainSnapshotsRejectStalePlayerSaves()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    mapping stale = before + ([]);
    mapping update = before + ([]);
    int startingRevision =
        to_int(before["runtime domain revision"]);
    int startingHitPoints = to_int(before["hitPoints"]);

    update["hitPoints"] = startingHitPoints + 1;
    update["holdings"] = ([
        "revision test holding": ([ "type": "castle" ])
    ]);
    DataAccess.savePlayerData(update);

    mapping saved = DataAccess.getPlayerData("gorthaur");
    ExpectEq(startingRevision + 1,
        to_int(saved["runtime domain revision"]));
    ExpectEq(startingHitPoints + 1, to_int(saved["hitPoints"]));

    string error = catch(DataAccess->savePlayerData(stale); nolog);
    mapping afterStaleSave = DataAccess.getPlayerData("gorthaur");
    ExpectTrue(stringp(error));
    ExpectEq(startingHitPoints + 1, to_int(afterStaleSave["hitPoints"]));
    ExpectEq(startingRevision + 1,
        to_int(afterStaleSave["runtime domain revision"]));

    afterStaleSave["hitPoints"] = startingHitPoints;
    afterStaleSave["holdings"] = before["holdings"];
    DataAccess.savePlayerData(afterStaleSave);
}

/////////////////////////////////////////////////////////////////////////////
void StalePlayerSaveWithUnchangedDomainSnapshotCanSaveOtherData()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    mapping stale = before + ([]);
    mapping update = before + ([]);
    int startingRevision =
        to_int(before["runtime domain revision"]);
    int startingHitPoints = to_int(before["hitPoints"]);

    update["holdings"] = ([
        "revision test holding": ([ "type": "castle" ])
    ]);
    DataAccess.savePlayerData(update);
    stale["holdings"] = update["holdings"];
    stale["hitPoints"] = startingHitPoints + 1;

    DataAccess.savePlayerData(stale);
    mapping saved = DataAccess.getPlayerData("gorthaur");
    ExpectEq(startingRevision + 1,
        to_int(saved["runtime domain revision"]));
    ExpectEq(startingHitPoints + 1, to_int(saved["hitPoints"]));

    saved["hitPoints"] = startingHitPoints;
    saved["holdings"] = before["holdings"];
    DataAccess.savePlayerData(saved);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDueWorkSnapshotSaveRejectsAStaleRevision()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    int startingRevision =
        to_int(before["runtime domain revision"]);
    mapping stale = before + ([]);
    stale["runtime domain revision"] = startingRevision + 1;

    ExpectFalse(getService("dueWork")->saveDueWorkSnapshotForTesting(
        "gorthaur", stale));

    mapping after = DataAccess.getPlayerData("gorthaur");
    ExpectEq(startingRevision,
        to_int(after["runtime domain revision"]));
    ExpectEq(before["trader"], after["trader"]);
}

/////////////////////////////////////////////////////////////////////////////
void ResourceSiteClaimAndRuntimeSnapshotCommitShareARevision()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    mapping snapshot = deep_copy(before);
    mapping secondOwner = deep_copy(DataAccess.getPlayerData("earl"));
    if (!mappingp(secondOwner["holdings"]))
    {
        secondOwner["holdings"] = ([]);
    }
    int startingRevision =
        to_int(snapshot["runtime domain revision"]);
    string siteIdentity = sprintf(
        "/areas/runtime-test/region.c|%dx%d|gold-vein|gold-ore",
        random(25), random(25));

    snapshot["holdings"]["resource site test holding"] = ([
        "resource site work orders": ([
            siteIdentity: ([
                "site identity": siteIdentity,
                "resource id": "gold-ore",
                "product":
                    "/lib/instances/items/materials/metal-ores/gold.c",
                "stock": 0
            ])
        ])
    ]);

    ExpectTrue(DataAccess.claimResourceSiteAndSaveRuntimeDomainSnapshot(
        "gorthaur", siteIdentity, "gold-ore",
        "resource site test holding", snapshot));
    ExpectEq(startingRevision + 1,
        snapshot["runtime domain revision"]);

    mapping restored = DataAccess.getPlayerData("gorthaur");
    ExpectEq(siteIdentity, restored["holdings"]
        ["resource site test holding"]["resource site work orders"]
        [siteIdentity]["site identity"]);
    ExpectEq(startingRevision + 1,
        restored["runtime domain revision"]);

    secondOwner["holdings"]["resource site test holding"] = ([
        "resource site work orders": ([
            siteIdentity: ([
                "site identity": siteIdentity,
                "resource id": "gold-ore",
                "product":
                    "/lib/instances/items/materials/metal-ores/gold.c",
                "stock": 0
            ])
        ])
    ]);
    int secondOwnerRevision =
        to_int(secondOwner["runtime domain revision"]);
    ExpectFalse(DataAccess.claimResourceSiteAndSaveRuntimeDomainSnapshot(
        "earl", siteIdentity, "gold-ore",
        "resource site test holding", secondOwner),
        "A different owner cannot claim an existing site identity");
    mapping secondOwnerAfter = DataAccess.getPlayerData("earl");
    ExpectEq(secondOwnerRevision,
        to_int(secondOwnerAfter["runtime domain revision"]));

    snapshot["runtime domain revision"] = startingRevision;
    ExpectFalse(DataAccess.claimResourceSiteAndSaveRuntimeDomainSnapshot(
        "gorthaur", siteIdentity, "gold-ore",
        "resource site test holding", snapshot),
        "A retry with a stale snapshot revision cannot recommit output");

    before["runtime domain revision"] = startingRevision + 1;
    DataAccess.savePlayerData(before);
    mapping restoredOriginal = DataAccess.getPlayerData("gorthaur");
    ExpectEq(before["holdings"], restoredOriginal["holdings"]);
}

/////////////////////////////////////////////////////////////////////////////
void ManualHarvestConsumesTheClaimedSitesPersistedReserve()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    mapping snapshot = deep_copy(before);
    string siteIdentity = sprintf(
        "/areas/runtime-test/region.c|%d-%dx%d|granite-quarry|granite",
        time(), random(25), random(25));
    string holding = "manual harvest reserve " + to_string(random(1000000));
    int startingRevision =
        to_int(snapshot["runtime domain revision"]);

    snapshot["holdings"][holding] = ([
        "resource site work orders": ([
            siteIdentity: ([
                "site identity": siteIdentity,
                "resource id": "granite",
                "source total": 1,
                "source remaining": 1,
                "stock": 0
            ])
        ])
    ]);

    ExpectTrue(DataAccess.claimResourceSiteAndSaveRuntimeDomainSnapshot(
        "gorthaur", siteIdentity, "granite", holding, snapshot));
    ExpectTrue(DataAccess.consumeResourceSiteReserveForManualHarvest(
        siteIdentity, "granite"));

    mapping afterDebit = DataAccess.getPlayerData("gorthaur");
    ExpectEq(0, afterDebit["holdings"][holding]
        ["resource site work orders"][siteIdentity]["source remaining"]);
    ExpectEq(startingRevision + 2,
        to_int(afterDebit["runtime domain revision"]));
    ExpectEq(before["trader"], afterDebit["trader"]);

    ExpectFalse(DataAccess.consumeResourceSiteReserveForManualHarvest(
        siteIdentity, "granite"));
    mapping afterExhaustion = DataAccess.getPlayerData("gorthaur");
    ExpectEq(startingRevision + 2,
        to_int(afterExhaustion["runtime domain revision"]));

    before["runtime domain revision"] =
        to_int(afterExhaustion["runtime domain revision"]);
    DataAccess.savePlayerData(before);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDueJourneyReadinessPersistsAndCanBeRestored()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    mapping snapshot = before + ([]);
    mapping trader = mappingp(before["trader"]) ?
        before["trader"] + ([]) : ([
            "record version": 2,
            "company": ([
                "firm name": "",
                "cash": 0,
                "bank": 0,
                "debt": 0,
                "starting choice": 0,
                "reputation": 0,
                "license level": 1,
                "warehouses": ([]),
                "active contracts": ([]),
                "hull projects": ([]),
                "journey": ([])
            ]),
            "location": "Eledhel",
            "experience": 0,
            "last interest calculation": 0,
            "last interest calculation year": 1,
            "vehicles": ({}),
            "trade runs": ([])
        ]);
    mapping company = trader["company"] + ([]);
    int worldMinute = getService("environment")->worldMinute();
    string requestId = sprintf("offline-ready-%d", time());

    company["journey"] = ([
        "request id": requestId,
        "status": "departed",
        "origin": "Eledhel",
        "destination": "Ethyl-Tirath",
        "route info": ([
            "type": "maritime",
            "days": 0,
            "danger": 0
        ]),
        "travel cost": 0,
        "vehicle id": "vehicle-0",
        "arrival minute": worldMinute,
        "event data": ([])
    ]);
    trader["company"] = company;
    snapshot["trader"] = trader;

    mapping processed = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot, worldMinute);
    ExpectTrue(processed["success"]);
    ExpectTrue(processed["changed"]);
    mapping interrupted = processed["data"] + ([]);
    interrupted["runtime domain revision"]++;
    ExpectFalse(getService("dueWork")->saveDueWorkSnapshotForTesting(
        "gorthaur", interrupted));
    ExpectTrue(getService("dueWork")->saveDueWorkSnapshotForTesting(
        "gorthaur", processed["data"]));

    mapping persisted = DataAccess.getPlayerData("gorthaur");
    ExpectEq("ready",
        persisted["trader"]["company"]["journey"]["status"]);
    ExpectEq("journey-ready:" + requestId,
        persisted["trader"]["company"]["journey"]
            ["arrival ready receipt"]);

    mapping restore = DataAccess.getPlayerData("gorthaur");
    if (member(before, "trader"))
    {
        restore["trader"] = before["trader"];
    }
    else
    {
        m_delete(restore, "trader");
    }
    restore["holdings"] = before["holdings"];
    restore["henchmen"] = before["henchmen"];
    DataAccess.savePlayerData(restore);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDueHullCompletionPersistsOneDeliveryAndReleasesWorkers()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    object owner = clone_object("/lib/tests/support/services/mockPlayer.c");
    owner->Name(sprintf("offlinehull%d%d", time(),
        random(1000000000)));
    owner->addPlayerHolding("eledhel trading post");
    owner->initializeTrader();
    object worker = owner->addHenchman("eledhel trading post", ([
        "name": "Persisted Hull Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string requestId = sprintf("persisted-hull-%d", time());
    string reference = "hull construction:" + requestId;
    worker->assignDuty("hull construction", reference);

    mapping domains = owner->snapshotDomainsForTest();
    mapping trader = owner->snapshotTraderForTest();
    mapping snapshot = before + ([]);
    snapshot["holdings"] = domains["holdings"];
    snapshot["henchmen"] = domains["henchmen"];
    snapshot["trader"] = trader["trader"];
    snapshot["runtime domain revision"] =
        before["runtime domain revision"];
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

    mapping processed = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    ExpectTrue(processed["success"]);
    ExpectTrue(getService("dueWork")->saveDueWorkSnapshotForTesting(
        "gorthaur", processed["data"]));

    mapping persisted = DataAccess.getPlayerData("gorthaur");
    ExpectEq("complete",
        persisted["trader"]["company"]["hull projects"][requestId]
            ["status"]);
    ExpectEq(1, sizeof(persisted["trader"]["vehicles"]));
    mapping retry = getService("dueWork")->
        processDueWorkSnapshotForTesting(persisted,
            getService("environment")->worldMinute());
    ExpectFalse(retry["changed"]);

    object recovered = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    recovered->addPlayerHolding("eledhel trading post");
    recovered->restoreDomainsForTest(persisted);
    recovered->restoreTraderForTest(([
        "trader": persisted["trader"]
    ]));
    ExpectEq("idle",
        recovered->getHenchmanById(worker->rosterId())->activity());
    ExpectEq(1, sizeof(recovered->getVehiclesAtLocation(
        "eledhel trading post")));

    mapping restore = DataAccess.getPlayerData("gorthaur");
    restore["holdings"] = before["holdings"];
    restore["henchmen"] = before["henchmen"];
    if (member(before, "trader"))
    {
        restore["trader"] = before["trader"];
    }
    else
    {
        m_delete(restore, "trader");
    }
    DataAccess.savePlayerData(restore);
    destruct(recovered);
    destruct(owner);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDueDomainProjectPersistsUpgradeAndReleasesWorker()
{
    mapping before = DataAccess.getPlayerData("maeglin");
    object owner = clone_object("/lib/tests/support/services/mockPlayer.c");
    owner->Name(sprintf("offlinedomain%d%d", time(),
        random(1000000000)));
    owner->addPlayerHolding("eledhel trading post");
    object worker = owner->addHenchman("eledhel trading post", ([
        "name": "Persisted Construction Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string element = "storehouse";
    string reference = "eledhel trading post:" + element + ":offline";
    worker->assignDuty("pending project", reference);

    mapping domains = owner->snapshotDomainsForTest();
    mapping snapshot = before + ([]);
    snapshot["holdings"] = domains["holdings"];
    snapshot["henchmen"] = domains["henchmen"];
    snapshot["trader"] = ([]);
    snapshot["runtime domain revision"] =
        before["runtime domain revision"];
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

    mapping processed = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    ExpectTrue(processed["success"]);
    ExpectTrue(processed["changed"]);
    ExpectTrue(getService("dueWork")->saveDueWorkSnapshotForTesting(
        "maeglin", processed["data"]));

    mapping persisted = DataAccess.getPlayerData("maeglin");
    ExpectTrue(member(persisted["holdings"]["eledhel trading post"]
        ["upgrades"], element));
    ExpectFalse(member(persisted["holdings"]["eledhel trading post"]
        ["pending projects"], element));
    mapping retry = getService("dueWork")->
        processDueWorkSnapshotForTesting(persisted,
            getService("environment")->worldMinute());
    ExpectTrue(retry["success"]);
    ExpectFalse(retry["changed"]);

    object recovered = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    recovered->addPlayerHolding("eledhel trading post");
    recovered->restoreDomainsForTest(persisted);
    ExpectEq("idle",
        recovered->getHenchmanById(worker->rosterId())->activity());

    mapping restore = DataAccess.getPlayerData("maeglin");
    restore["holdings"] = before["holdings"];
    restore["henchmen"] = before["henchmen"];
    if (member(before, "trader"))
    {
        restore["trader"] = before["trader"];
    }
    else
    {
        m_delete(restore, "trader");
    }
    DataAccess->savePlayerData(restore);
    destruct(recovered);
    destruct(owner);
}

/////////////////////////////////////////////////////////////////////////////
void FailedDomainSnapshotRollsBackTheCompletePlayerSave()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    mapping update = before + ([]);
    object unsupported = clone_object("/lib/items/item.c");
    update["hitPoints"] = to_int(before["hitPoints"]) + 1;
    update["holdings"] = ([
        "argalach castle": ([ "unsupported value": unsupported ])
    ]);

    string error = catch(DataAccess->savePlayerData(update); nolog);
    mapping restored = DataAccess.getPlayerData("gorthaur");

    ExpectTrue(stringp(error));
    ExpectEq(before["hitPoints"], restored["hitPoints"]);
    ExpectEq(before["holdings"], restored["holdings"]);

    DataAccess.savePlayerData(before);
    destruct(unsupported);
}

/////////////////////////////////////////////////////////////////////////////
void PlayerSaveRoundTripsTradingStateAndVehicleAssignments()
{
    object player = makeTradingPlayer();
    mapping playerSnapshot = player->snapshotTraderForTest();
    mapping expected = playerSnapshot["trader"];
    DataAccess.savePlayerData(tradingPlayerData(player));

    mapping restoredData = DataAccess.getPlayerData("gorthaur");
    ExpectEq(expected, restoredData["trader"]);

    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->restoreTraderForTest(restoredData);

    mapping warehouse = restored->getWarehouse("Eledhel");
    object *vehicles = restored->getVehicles();
    ExpectEq("Durable Trading Company", restored->getFirmName());
    ExpectEq(225, restored->getCash());
    ExpectEq(100, restored->getBank());
    ExpectEq(5000, restored->getDebt());
    ExpectEq("Eledhel", restored->getCurrentLocation());
    ExpectEq(45, restored->getTradingExperience());
    ExpectEq(7, warehouse["inventory"]["grain"]);
    ExpectEq(1, sizeof(vehicles));

    object vehicle = vehicles[0];
    mapping components = vehicle->getComponents();
    ExpectEq("Eledhel", vehicle->getLocation());
    ExpectTrue(vehicle->getCurrentStructure() <
        vehicle->getMaxStructure());
    ExpectEq("basic wagon frame", components["frame"]);
    ExpectEq("wagon cargo bed", components["cargo1"]);
    ExpectEq("unbuilt cargo", components["cargo2"]);
    mapping materials = vehicle->getComponentMaterials("cargo1");
    ExpectEq("oak", materials["wood"]);
    ExpectEq(3, vehicle->getCargoQuantity("grain"));
    mapping crew = vehicle->getCrew();
    ExpectFalse(member(crew, "driver"));
    ExpectTrue(objectp(restored->getVehicleForTradeRun("grain-run")));
    mapping contracts = restored->getActiveContracts();
    ExpectEq(125, contracts["grain-run"]["reward"]);

    disposeTradingPlayer(restored);
    disposeTradingPlayer(player);
    DataAccess.savePlayerData(emptyTraderPlayerData());
}

/////////////////////////////////////////////////////////////////////////////
void EmptyTradingSnapshotClearsPreviouslySavedState()
{
    object player = makeTradingPlayer();
    DataAccess.savePlayerData(tradingPlayerData(player));

    DataAccess.savePlayerData(emptyTraderPlayerData());

    mapping restoredData = DataAccess.getPlayerData("gorthaur");
    ExpectFalse(member(restoredData, "trader"));

    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->initializeTrader();
    restored->addVehicle("wagon", "Eledhel");
    restored->acceptContract("stale-run", ([ "reward": 50 ]));
    object staleVehicle = restored->getVehicles()[0];
    restored->assignVehicleToTradeRun("stale-run", staleVehicle);
    restored->restoreTraderForTest(restoredData);
    restored->initializeTrader();

    ExpectEq(0, sizeof(restored->getVehicles()));
    ExpectEq("", restored->getCurrentLocation());
    ExpectEq(0, sizeof(restored->getActiveContracts()));
    ExpectFalse(objectp(restored->getVehicleForTradeRun("stale-run")));
    ExpectEq("Unnamed Trading Company", restored->getFirmName());

    disposeTradingPlayer(restored);
    disposeTradingPlayer(player);
    DataAccess.savePlayerData(emptyTraderPlayerData());
}

/////////////////////////////////////////////////////////////////////////////
void FailedTradingSnapshotRollsBackTheCompletePlayerSave()
{
    object player = makeTradingPlayer();
    mapping baseline = tradingPlayerData(player);
    DataAccess.savePlayerData(baseline);
    mapping before = DataAccess.getPlayerData("gorthaur");
    mapping update = before + ([]);
    object unsupported = clone_object("/lib/items/item.c");
    mapping playerSnapshot = player->snapshotTraderForTest();
    mapping snapshot = playerSnapshot["trader"];

    update["hitPoints"] = to_int(before["hitPoints"]) + 1;
    snapshot["company"]["active contracts"]["unsupported"] =
        ([ "value": unsupported ]);
    update["trader"] = snapshot;

    string error = catch(DataAccess->savePlayerData(update); nolog);
    mapping restored = DataAccess.getPlayerData("gorthaur");
    ExpectTrue(stringp(error));
    ExpectEq(before["hitPoints"], restored["hitPoints"]);
    ExpectEq(before["trader"], restored["trader"]);

    destruct(unsupported);
    disposeTradingPlayer(player);
    DataAccess.savePlayerData(emptyTraderPlayerData());
}

/////////////////////////////////////////////////////////////////////////////
void SavingSameCombatStatisticMultipleTimesIncrementsTimesKilled()
{
    DataAccess.saveCombatStatistics("gorthaur",
        "/lib/realizations/monster.c#bob", "bob", 10);

    int dbHandle = db_connect(RealmsDatabase());
    db_exec(dbHandle, "select * from combatStatistics");
    mixed result = db_fetch(dbHandle);
    while(db_fetch(dbHandle));

    db_close(dbHandle);
    ExpectEq(1, result[0], "stat id");
    ExpectEq("bob", result[1], "name");
    ExpectEq(10, result[2], "level");
    ExpectEq("/lib/realizations/monster.c#bob", result[3], "key");
    ExpectEq(1, result[4], "times killed");
    ExpectEq(2, result[5], "player id");
    ExpectEq(1, result[6], "is nemesis");
    ExpectEq(1, result[7], "is best kill");

    DataAccess.saveCombatStatistics("gorthaur",
        "/lib/realizations/monster.c#bob", "bob", 10);

    dbHandle = db_connect(RealmsDatabase());
    db_exec(dbHandle, "select * from combatStatistics");
    result = db_fetch(dbHandle);
    while(db_fetch(dbHandle));
    db_close(dbHandle);

    ExpectEq(2, result[4], "times killed has incremented");
}

/////////////////////////////////////////////////////////////////////////////
void SavingUpdatesNemesisToMostFrequentKillWithHighestLevel()
{
    DataAccess.saveCombatStatistics("gorthaur",
        "/lib/realizations/monster.c#fred", "fred", 12);

    int dbHandle = db_connect(RealmsDatabase());
    db_exec(dbHandle, "select * from combatStatistics");
    mixed result = db_fetch(dbHandle);
    ExpectEq("bob", result[1], "name");
    ExpectEq(1, result[6], "is nemesis");

    result = db_fetch(dbHandle);
    ExpectEq("fred", result[1], "name");
    ExpectEq(0, result[6], "is nemesis");

    while(db_fetch(dbHandle));
    db_close(dbHandle);

    DataAccess.saveCombatStatistics("gorthaur",
        "/lib/realizations/monster.c#fred", "fred", 12);

    dbHandle = db_connect(RealmsDatabase());
    db_exec(dbHandle, "select * from combatStatistics");
    result = db_fetch(dbHandle);
    ExpectEq("bob", result[1], "name");
    ExpectEq(0, result[6], "is nemesis");

    result = db_fetch(dbHandle);
    ExpectEq("fred", result[1], "name");
    ExpectEq(1, result[6], "is nemesis");

    while(db_fetch(dbHandle));
    db_close(dbHandle);
}

/////////////////////////////////////////////////////////////////////////////
void SavingUpdatesBestKillToKillWithHighestLevel()
{
    int dbHandle = db_connect(RealmsDatabase());
    db_exec(dbHandle, "select * from combatStatistics");
    db_fetch(dbHandle);
    mixed result = db_fetch(dbHandle);
    ExpectEq("fred", result[1], "name");
    ExpectEq(1, result[7], "is best kill");
    while(db_fetch(dbHandle));
    db_close(dbHandle);

    DataAccess.saveCombatStatistics("gorthaur",
        "/lib/realizations/monster.c#dwight", "dwight", 14);

    dbHandle = db_connect(RealmsDatabase());
    db_exec(dbHandle, "select * from combatStatistics");
    db_fetch(dbHandle);
    result = db_fetch(dbHandle);
    ExpectEq("fred", result[1], "name");
    ExpectEq(0, result[7], "is best kill");

    result = db_fetch(dbHandle);
    ExpectEq("dwight", result[1], "name");
    ExpectEq(1, result[7], "is best kill");

    while(db_fetch(dbHandle));
    db_close(dbHandle);
}

/////////////////////////////////////////////////////////////////////////////
void BestKillMeetsLevelReturnsTrueWhenLevelMet()
{
    ExpectTrue(DataAccess.bestKillMeetsLevel("gorthaur", 10));
}

/////////////////////////////////////////////////////////////////////////////
void BestKillMeetsLevelReturnsFalseWhenLevelNotMet()
{
    ExpectFalse(DataAccess.bestKillMeetsLevel("gorthaur", 20));
}

/////////////////////////////////////////////////////////////////////////////
void RacialKillsMeetCountCorrectlyReturns()
{
    ExpectFalse(DataAccess.racialKillsMeetCount("gorthaur", "orc", 2));
    DataAccess.saveCombatStatisticsForRace("gorthaur", "orc");

    ExpectFalse(DataAccess.racialKillsMeetCount("gorthaur", "orc", 2));
    DataAccess.saveCombatStatisticsForRace("gorthaur", "orc");

    ExpectTrue(DataAccess.racialKillsMeetCount("gorthaur", "orc", 2));
}

/////////////////////////////////////////////////////////////////////////////
void GetBestKillReturnsBestKill()
{
    DataAccess.saveCombatStatistics("gorthaur",
        "/lib/realizations/monster.c#dwight", "dwight", 14);

    ExpectEq(([ "name": "dwight",
                "level": 14,
                "key": "/lib/realizations/monster.c#dwight",
                "times killed": 2 ]),
        DataAccess.getBestKill("gorthaur"));
}

/////////////////////////////////////////////////////////////////////////////
void GetNemesisKillReturnsNemesis()
{
    DataAccess.saveCombatStatistics("gorthaur",
        "/lib/realizations/monster.c#fred", "fred", 12);

    ExpectEq((["name": "fred",
        "level" : 12,
        "key" : "/lib/realizations/monster.c#fred",
        "times killed" : 3]),
        DataAccess.getNemesis("gorthaur"));
}

/////////////////////////////////////////////////////////////////////////////
void GetOpinionOfCharacterReturnsCorrectValue()
{
    DataAccess.setOpinionOfCharacter("gorthaur",
        "/lib/realizations/monster.c#fred", 6);

    ExpectEq(6, DataAccess.getOpinionOfCharacter("gorthaur", "/lib/realizations/monster.c#fred"));
}

/////////////////////////////////////////////////////////////////////////////
void GetCharacterStateReturnsCorrectValue()
{
    DataAccess.setCharacterState("gorthaur",
        "/lib/realizations/monster.c#fred", "first state");

    ExpectEq("first state", DataAccess.getCharacterState("gorthaur", "/lib/realizations/monster.c#fred"));
}

/////////////////////////////////////////////////////////////////////////////
void GetPlayerDomainsReturnsCorrectValue()
{
    mapping data = SetupDomain();

    DataAccess.savePlayerDomains("gorthaur", data);
    DataAccess.savePlayerDomains("gorthaur", data);

    mapping loadedData = DataAccess.getPlayerDomains("gorthaur");

    ExpectEq(data["domains"], loadedData);
}

/////////////////////////////////////////////////////////////////////////////
void UpdatesToHenchmanTraitsSavedCorrectly()
{
    mapping data = SetupDomain();

    DataAccess.savePlayerDomains("gorthaur", data);
    mapping loadedData = DataAccess.getPlayerDomains("gorthaur");

    ExpectEq(data["domains"]["argalach castle"]["keep"]["components"]["main stone keep"]["henchmen"],
        loadedData["argalach castle"]["keep"]["components"]["main stone keep"]["henchmen"]);

    data["domains"]["argalach castle"]["keep"]["components"]["main stone keep"]["henchmen"]
        ["3 - Tantor the Unclean"]["traits"] = ({
            "/lib/instances/traits/domains/master-stonemason.c",
            "/lib/instances/traits/personality/boorish.c",
            "/lib/instances/traits/personality/drunkard.c"
            });

    DataAccess.savePlayerDomains("gorthaur", data);
    loadedData = DataAccess.getPlayerDomains("gorthaur");

    ExpectEq(data["domains"]["argalach castle"]["keep"]["components"]["main stone keep"]["henchmen"],
        loadedData["argalach castle"]["keep"]["components"]["main stone keep"]["henchmen"]);
}

/////////////////////////////////////////////////////////////////////////////
void RemovingFinalHenchmanTraitClearsTheSavedTrait()
{
    mapping data = SetupDomain();
    DataAccess.savePlayerDomains("gorthaur", data);

    data["domains"]["argalach castle"]["keep"]["components"]
        ["main stone keep"]["henchmen"]["3 - Tantor the Unclean"]["traits"] =
        ({});

    DataAccess.savePlayerDomains("gorthaur", data);
    mapping loadedData = DataAccess.getPlayerDomains("gorthaur");

    ExpectEq(({}), loadedData["argalach castle"]["keep"]["components"]
        ["main stone keep"]["henchmen"]["3 - Tantor the Unclean"]["traits"]);
}

/////////////////////////////////////////////////////////////////////////////
void HenchmanResetsLeadingTroopsToIdleWhenIdNotSet()
{
    mapping data = SetupDomain();

    data["domains"]["argalach castle"]["keep"]["components"]["main stone keep"]["henchmen"]
        ["3 - Tantor the Unclean"]["activity"] = "leading troops";

    DataAccess.savePlayerDomains("gorthaur", data);
    mapping loadedData = DataAccess.getPlayerDomains("gorthaur");

    ExpectEq("idle", loadedData["argalach castle"]["keep"]["components"]
        ["main stone keep"]["henchmen"]["3 - Tantor the Unclean"]["activity"]);
}

/////////////////////////////////////////////////////////////////////////////
void UpdatesToUnitTraitsSavedCorrectly()
{
    mapping data = SetupDomain();

    DataAccess.savePlayerDomains("gorthaur", data);
    mapping loadedData = DataAccess.getPlayerDomains("gorthaur");

    ExpectEq(data["domains"]["argalach castle"]["keep"]["components"]["main stone keep"]["units"],
        loadedData["argalach castle"]["keep"]["components"]["main stone keep"]["units"]);

    data["domains"]["argalach castle"]["keep"]["components"]["main stone keep"]["units"]
        ["3 - Weasel Brigade"]["traits"] = ({
            "magic armor",
            "confident",
            "well-rested"
            });

    DataAccess.savePlayerDomains("gorthaur", data);
    loadedData = DataAccess.getPlayerDomains("gorthaur");

    ExpectEq(data["domains"]["argalach castle"]["keep"]["components"]["main stone keep"]["units"],
        loadedData["argalach castle"]["keep"]["components"]["main stone keep"]["units"]);
}

/////////////////////////////////////////////////////////////////////////////
void EmptyHenchmanRosterRemovesPreviouslySavedWorkers()
{
    mapping data = SetupDomain();
    DataAccess.savePlayerDomains("gorthaur", data);

    data["domains"]["argalach castle"]["keep"]["components"]
        ["main stone keep"]["henchmen"] = ([]);

    DataAccess.savePlayerDomains("gorthaur", data);
    mapping loadedData = DataAccess.getPlayerDomains("gorthaur");

    ExpectEq(([]), loadedData["argalach castle"]["keep"]["components"]
        ["main stone keep"]["henchmen"]);
}

/////////////////////////////////////////////////////////////////////////////
void EmptyDomainSnapshotRemovesPreviouslySavedDomains()
{
    DataAccess.savePlayerDomains("gorthaur", SetupDomain());
    DataAccess.savePlayerDomains("gorthaur", ([ "domains": ([]) ]));

    ExpectEq(([]), DataAccess.getPlayerDomains("gorthaur"));
}

/////////////////////////////////////////////////////////////////////////////
void RuntimeDomainSnapshotRoundTripsCommittedAndPendingProjectData()
{
    mapping snapshot = ([
        "holdings": ([
            "argalach castle": ([
                "type": "stone keep",
                "upgrades": ([
                    "keep": ([
                        "name": "stone keep",
                        "construction started": 100,
                        "construction completion": 200,
                        "selected sections": ([
                            "stone": ([
                                "selection": "granite blocks",
                                "materials": ([ "stone": "granite" ])
                            ])
                        ])
                    ])
                ]),
                "pending projects": ([
                    "north tower": ([
                        "name": "ballista north tower",
                        "construction started": 300,
                        "construction completion": 900,
                        "assigned workers": ([
                            "engineer": ([
                                "Tantor the Unclean": ([
                                    "worker name": "Tantor the Unclean",
                                    "temporary hire data": ([
                                        "type": "engineer",
                                        "persona": "swordsman",
                                        "level": 9
                                    ])
                                ])
                            ])
                        ])
                    ])
                ]),
                "future domain field": ([
                    "values": ({ "unknown", 17, 2.5 })
                ])
            ])
        ]),
        "henchmen": ([
            "argalach castle": ([
                "Tantor the Unclean": ([
                    "record version": 1,
                    "follower data": "npc state string",
                    "inventory data": ([
                        "money": 0,
                        "inventory": ([])
                    ])
                ])
            ])
        ])
    ]);

    DataAccess.savePlayerDomains("gorthaur", snapshot);
    mapping loadedData = DataAccess.getPlayerData("gorthaur");

    ExpectEq(snapshot["holdings"], loadedData["holdings"]);
    ExpectEq(snapshot["henchmen"], loadedData["henchmen"]);
}

/////////////////////////////////////////////////////////////////////////////
void RuntimeDomainSnapshotsSupportValuesLargerThanBlobLimit()
{
    mapping before = DataAccess.getPlayerData("gorthaur");
    string chunk = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
        "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
    string *segments = allocate(700);

    for (int index = 0; index < sizeof(segments); index++)
    {
        segments[index] = chunk;
    }

    string largeValue = implode(segments, "");
    mapping snapshot = ([
        "holdings": ([
            "large snapshot test": ([ "payload": largeValue ])
        ]),
        "henchmen": ([]),
        "trader": before["trader"]
    ]);

    DataAccess.savePlayerDomains("gorthaur", snapshot);
    mapping loadedData = DataAccess.getPlayerData("gorthaur");
    string loadedValue =
        loadedData["holdings"]["large snapshot test"]["payload"];

    ExpectEq(sizeof(largeValue), sizeof(loadedValue));
    ExpectEq(largeValue, loadedValue);

    DataAccess.savePlayerDomains("gorthaur", ([
        "holdings": before["holdings"],
        "henchmen": before["henchmen"],
        "trader": before["trader"]
    ]));
}

/////////////////////////////////////////////////////////////////////////////
void EmptyRuntimeDomainSnapshotRemovesPriorHoldingsAndHenchmen()
{
    mapping snapshot = ([
        "holdings": ([ "argalach castle": ([ "type": "stone keep" ]) ]),
        "henchmen": ([ "argalach castle": ([ "Tantor": ([
            "record version": 1,
            "follower data": "npc state string",
            "inventory data": ([ "money": 0, "inventory": ([]) ])
        ]) ]) ])
    ]);

    DataAccess.savePlayerDomains("gorthaur", snapshot);
    DataAccess.savePlayerDomains("gorthaur", ([
        "holdings": ([]),
        "henchmen": ([])
    ]));
    mapping loadedData = DataAccess.getPlayerData("gorthaur");

    ExpectEq(([]), loadedData["holdings"]);
    ExpectEq(([]), loadedData["henchmen"]);
}

