//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Environment;
object Resident;
string QuestPath =
    "/areas/northern-road/north-gate/quests/water-for-gardens.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("northgatetest");
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Environment =
        clone_object("/lib/tests/support/environment/harvestRoom.c");
    move_object(Player, Environment);
    set_this_player(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Resident))
    {
        destruct(Resident);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(Environment))
    {
        destruct(Environment);
    }
}

/////////////////////////////////////////////////////////////////////////////
void ClemenceCanAssignTheGardenWaterInvestigation()
{
    Resident = clone_object(
        "/areas/northern-road/north-gate/market-gardens/characters/"
        "clemence.c");
    move_object(Resident, Environment);

    object events = load_object(
        "/areas/northern-road/north-gate/quests/resident-events.c");

    ExpectTrue(events->receiveEvent(Resident,
        "northGateBeginWater", Player));
    ExpectEq("started", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void WaterFindingsMustBeGatheredInOrder()
{
    object quest = load_object(QuestPath);
    ExpectTrue(Player->beginQuest(QuestPath));
    ExpectFalse(quest->receiveEvent(Player, "inspectSluice"));

    object turnBook = load_object(
        "/areas/northern-road/north-gate/market-gardens/2x2.c");
    move_object(Player, turnBook);
    set_this_player(Player);
    ExpectTrue(turnBook->investigate("turn book"));
    ExpectEq("turn recorded", Player->questState(QuestPath));

    object sluice = load_object(
        "/areas/northern-road/north-gate/market-gardens/3x1.c");
    move_object(Player, sluice);
    set_this_player(Player);
    ExpectTrue(sluice->investigate("sluice board"));
    ExpectEq("sluice checked", Player->questState(QuestPath));

    object alderCut = load_object(
        "/areas/northern-road/north-gate/4x5.c");
    move_object(Player, alderCut);
    set_this_player(Player);
    ExpectTrue(alderCut->investigate("Alder Cut"));
    ExpectEq("cut checked", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void WaterInvestigationCanPostAWitnessedSharedTurn()
{
    object quest = load_object(QuestPath);
    ExpectTrue(Player->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(Player, "inspectTurnBook"));
    ExpectTrue(quest->receiveEvent(Player, "inspectSluice"));
    ExpectTrue(quest->receiveEvent(Player, "inspectAlderCut"));
    ExpectTrue(quest->receiveEvent(Player, "postSharedTurn"));
    ExpectTrue(Player->questIsCompleted(QuestPath));
    ExpectEq("shared turn posted", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void WaterInvestigationCanReportTheNightAdjustment()
{
    object quest = load_object(QuestPath);
    ExpectTrue(Player->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(Player, "inspectTurnBook"));
    ExpectTrue(quest->receiveEvent(Player, "inspectSluice"));
    ExpectTrue(quest->receiveEvent(Player, "inspectAlderCut"));
    ExpectTrue(quest->receiveEvent(Player, "reportNightAdjustment"));
    ExpectTrue(Player->questIsCompleted(QuestPath));
    ExpectEq("night shift reported", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void GardenWaterUsesTheExistingEratorHolding()
{
    object service = getService("domain");
    mapping holding = service->getAuthoredHolding("house erator");

    ExpectTrue(mappingp(holding));
    ExpectEq("house-erator", holding["id"]);
    ExpectEq("/areas/eledhel/estates/erator/grounds/0x0.c",
        holding["entry point"]);
    ExpectFalse(service->getPlayerHolding(Player, "house erator"));
}
