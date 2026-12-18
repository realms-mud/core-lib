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
    ignoreList += ({ "restoreHenchman", "restoreVehicle" });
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
private object restoreHenchman(mapping record)
{
    object ret = 0;
    if (mappingp(record) && record["record version"] == 1 &&
        stringp(record["follower data"]))
    {
        ret = clone_object("/lib/realizations/henchman.c");
        mixed errors = catch(ret->restoreFollowerData(
            record["follower data"]); nolog);
        if (errors)
        {
            destruct(ret);
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void DueWorkDrainsOnceAfterFreshProcessStarts()
{
    mapping before = DataAccess->getPlayerData("gorthaur");
    int startingRevision =
        to_int(before["runtime domain revision"]);
    string projectElement = "storehouse";
    mapping beforeHolding = before["holdings"]["eledhel trading post"];
    mapping beforeProjects = mappingp(beforeHolding["pending projects"]) ?
        beforeHolding["pending projects"] : ([]);
    mapping pendingProject =
        beforeProjects[projectElement];
    mapping beforeWorkOrder = before["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    mapping beforeJourney = before["trader"]["company"]["journey"];
    string journeyId = beforeJourney["request id"];
    string builderId = "";
    if (mappingp(pendingProject) &&
        mappingp(pendingProject["assigned workers"]) &&
        mappingp(pendingProject["assigned workers"]["stonemason"]))
    {
        string *builderIds = m_indices(
            pendingProject["assigned workers"]["stonemason"]);
        if (sizeof(builderIds))
        {
            builderId = builderIds[0];
        }
    }
    mapping beforeHenchmen = mappingp(before["henchmen"]) ?
        before["henchmen"]["eledhel trading post"] : ([]);
    object builder = restoreHenchman(beforeHenchmen[builderId]);

    ExpectTrue(mappingp(pendingProject));
    ExpectTrue(pendingProject["construction completion"] <= time());
    ExpectTrue(objectp(builder));
    mapping builderDuty = builder->dutyAssignment();
    ExpectEq("pending project", builderDuty["duty"]);
    destruct(builder);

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
    mapping completedHolding =
        completed["holdings"]["eledhel trading post"];
    mapping completedProject =
        completedHolding["upgrades"][projectElement];
    ExpectEq(startingRevision + 1,
        to_int(completed["runtime domain revision"]));
    ExpectFalse(member(completedHolding["pending projects"], projectElement));
    ExpectTrue(mappingp(completedProject));
    ExpectEq(pendingProject["construction started"],
        completedProject["construction started"]);
    ExpectEq(to_int(beforeHolding["topology revision"]) + 1,
        to_int(completedHolding["topology revision"]));
    mapping completedHenchmen = completed["henchmen"]
        ["eledhel trading post"];
    builder = restoreHenchman(completedHenchmen[builderId]);
    ExpectTrue(objectp(builder));
    ExpectEq("idle", builder->activity());
    destruct(builder);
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
    mapping replayHolding = replay["holdings"]["eledhel trading post"];
    ExpectEq(to_int(completed["runtime domain revision"]),
        to_int(replay["runtime domain revision"]));
    ExpectFalse(member(replayHolding["pending projects"], projectElement));
    ExpectEq(completedProject,
        replayHolding["upgrades"][projectElement]);
    ExpectEq(completedHolding["topology revision"],
        replayHolding["topology revision"]);
    ExpectEq(completedWorkOrder["stock"], replayWorkOrder["stock"]);
    ExpectEq(completedWorkOrder["source remaining"],
        replayWorkOrder["source remaining"]);
    ExpectEq(completedJourney["arrival ready receipt"],
        replay["trader"]["company"]["journey"]
            ["arrival ready receipt"]);
    ExpectEq(completed["trader"]["vehicles"][0]["item data"],
        replay["trader"]["vehicles"][0]["item data"]);
    mapping replayHenchmen = replay["henchmen"]
        ["eledhel trading post"];
    builder = restoreHenchman(replayHenchmen[builderId]);
    ExpectTrue(objectp(builder));
    ExpectEq("idle", builder->activity());
    destruct(builder);
}
