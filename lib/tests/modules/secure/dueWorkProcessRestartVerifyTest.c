//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object DataAccess;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    setRestoreCaller(this_object());
    ignoreList += ({ "restoreVehicle" });
    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
}

/////////////////////////////////////////////////////////////////////////////
void TearDown()
{
    if (objectp(DataAccess))
    {
        destruct(DataAccess);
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
void DueWorkDrainsOnceAfterFreshProcessStarts()
{
    mapping before = DataAccess->getPlayerData("gorthaur");
    int startingRevision =
        to_int(before["runtime domain revision"]);
    mapping beforeWorkOrder = before["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    mapping beforeJourney = before["trader"]["company"]["journey"];
    string journeyId = beforeJourney["request id"];
    ExpectEq(0, beforeWorkOrder["stock"]);
    ExpectEq(12, beforeWorkOrder["source remaining"]);
    object vehicle = restoreVehicle(before["trader"]["vehicles"][0]);
    ExpectTrue(member(vehicle->query("pending construction"),
        "cargo1"));
    ExpectEq("departed", beforeJourney["status"]);
    destruct(vehicle);

    getService("dueWork")->runDueWorkBatchForTesting(({}));

    mapping completed = DataAccess->getPlayerData("gorthaur");
    mapping completedWorkOrder = completed["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    ExpectEq(startingRevision + 1,
        to_int(completed["runtime domain revision"]));
    ExpectEq(4, completedWorkOrder["stock"]);
    ExpectEq(10, completedWorkOrder["source remaining"]);
    mapping completedJourney = completed["trader"]["company"]["journey"];
    ExpectEq("ready", completedJourney["status"]);
    ExpectEq("journey-ready:" + journeyId,
        completedJourney["arrival ready receipt"]);
    ExpectEq(2, sizeof(completed["trader"]["vehicles"]));
    vehicle = restoreVehicle(completed["trader"]["vehicles"][0]);
    ExpectEq("wagon cargo bed", vehicle->getComponents()["cargo1"]);
    ExpectEq("oak",
        vehicle->getComponentMaterials("cargo1")["wood"]);
    ExpectEq(0, sizeof(vehicle->query("pending construction")));
    destruct(vehicle);

    getService("dueWork")->runDueWorkBatchForTesting(({}));

    mapping replay = DataAccess->getPlayerData("gorthaur");
    mapping replayWorkOrder = replay["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    ExpectEq(to_int(completed["runtime domain revision"]),
        to_int(replay["runtime domain revision"]));
    ExpectEq(completedWorkOrder["stock"], replayWorkOrder["stock"]);
    ExpectEq(completedWorkOrder["source remaining"],
        replayWorkOrder["source remaining"]);
    ExpectEq(completedJourney["arrival ready receipt"],
        replay["trader"]["company"]["journey"]
            ["arrival ready receipt"]);
    ExpectEq(completed["trader"]["vehicles"][0]["item data"],
        replay["trader"]["vehicles"][0]["item data"]);
}
