//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Database;
object DataAccess;
object Player;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    setRestoreCaller(this_object());
    ignoreList += ({ "restoreVehicle" });
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database->PrepDatabase();

    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    DataAccess->savePlayerData(Database->Gorthaur());
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("Gorthaur");
    Player->addPlayerHolding("eledhel trading post");
    Player->initializeTrader();
    Player->setCurrentLocation("Eledhel");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
void TearDown()
{
    if (objectp(DataAccess))
    {
        destruct(DataAccess);
    }
    if (objectp(Database))
    {
        destruct(Database);
    }
}

/////////////////////////////////////////////////////////////////////////////
private object restoreVehicle(mapping record)
{
    object vehicle = clone_object("/lib/items/vehicle.c");
    vehicle->set("all", record["item data"]);
    vehicle->set("current structure", record["current structure"]);
    return vehicle;
}

/////////////////////////////////////////////////////////////////////////////
void PersistsDueWorkForNextProcess()
{
    Player->seedDomainUpgradeForTest("eledhel trading post", "trading",
        "mining company");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object dueWork = getService("dueWork");
    dueWork->reconcileDomainProductionForPlayer(Player, 0);

    object miner = Player->addHenchman("eledhel trading post", ([
        "name": "Process Restart Mine Worker",
        "type": "miner",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Process Restart Mine Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object builder = Player->addHenchman("eledhel trading post", ([
        "name": "Process Restart Construction Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object domainService = getService("domain");
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", miner->rosterId()));
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", foreman->rosterId()));
    ExpectTrue(Player->setDomainFacilityProductionTimeForTest(
        "eledhel trading post", time() - 2 * 3600));

    string projectElement = "storehouse";
    string projectReference =
        "eledhel trading post:storehouse:process-restart";
    builder->assignDuty("pending project", projectReference);

    object vehicle = Player->addVehicle("wagon", "eledhel trading post");
    vehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("wagon"));
    vehicle->set("pending construction", ([
        "cargo1": ([
            "component": "wagon cargo bed",
            "construction started": time() - 60,
            "construction completion": time() - 1,
            "materials": ([ "wood": "oak" ])
        ])
    ]));

    object caravel = Player->addVehicle("caravel", "Eledhel");
    caravel->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("caravel"));
    string journeyId = sprintf("process-restart-%d-%d", time(),
        random(1000000000));
    getService("travel")->beginJourney(Player, journeyId, "Eledhel",
        "Ethyl-Tirath", ([ "type": "maritime", "days": 0, "danger": 0 ]),
        0, caravel, ([]));

    mapping domains = Player->snapshotDomainsForTest();
    mapping trader = Player->snapshotTraderForTest();
    domains["holdings"]["eledhel trading post"]["pending projects"] =
        ([ projectElement: ([
            "construction started": time() - 600,
            "construction completion": time() - 1,
            "assignment reference": projectReference,
            "assigned workers": ([
                "stonemason": ([
                    builder->rosterId(): ([
                        "worker id": builder->rosterId()
                    ])
                ])
            ])
        ]) ]);
    mapping seededWorkOrder = domains["holdings"]["eledhel trading post"]
        ["facility work orders"]["mining company"];
    seededWorkOrder["stock"] = 0;
    seededWorkOrder["source remaining"] = 12;
    seededWorkOrder["last processed"] = time() - 2 * 3600;
    mapping snapshot = DataAccess->getPlayerData("gorthaur");
    snapshot["holdings"] = domains["holdings"];
    snapshot["henchmen"] = domains["henchmen"];
    snapshot["trader"] = trader["trader"];
    snapshot["trader"]["company"]["journey"]["arrival minute"] =
        getService("environment")->worldMinute() - 1;
    DataAccess->savePlayerData(snapshot);

    mapping persisted = DataAccess->getPlayerData("gorthaur");
    object persistedVehicle = restoreVehicle(
        persisted["trader"]["vehicles"][0]);
    mapping pending = persistedVehicle->query("pending construction");

    ExpectEq(2, sizeof(persisted["trader"]["vehicles"]));
    ExpectTrue(member(pending, "cargo1"));
    ExpectTrue(pending["cargo1"]["construction completion"] <= time());
    mapping persistedWorkOrder = persisted["holdings"]
        ["eledhel trading post"]
        ["facility work orders"]["mining company"];
    ExpectEq(0, persistedWorkOrder["stock"]);
    ExpectEq(12, persistedWorkOrder["source remaining"]);
    destruct(persistedVehicle);
}
