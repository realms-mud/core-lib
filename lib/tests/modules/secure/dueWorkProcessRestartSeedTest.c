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
void PersistsDueVehicleComponentForNextProcess()
{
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
    destruct(persistedVehicle);
}
