//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
string QuestPath =
    "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/"
    "quests/fold-bell.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("willowstonefoldtest");
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    set_this_player(Player);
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
void TerenCanAssignTheFoldBellSearch()
{
    object room = clone_object(
        "/lib/tests/support/environment/harvestRoom.c");
    object resident = clone_object(
        "/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/characters/shepherd.c");
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/quests/resident-events.c");

    move_object(Player, room);
    move_object(resident, room);
    ExpectTrue(events->receiveEvent(resident,
        "willowstoneBeginFoldBell", Player));
    ExpectEq("started", Player->questState(QuestPath));

    destruct(resident);
    destruct(room);
}

/////////////////////////////////////////////////////////////////////////////
void FoldBellSearchRequiresTheGateAndWoolClues()
{
    object quest = load_object(QuestPath);
    object gate = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/3x3.c");
    object wall = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/2x3.c");
    object fold = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/2x2.c");

    ExpectTrue(Player->beginQuest(QuestPath));
    move_object(Player, fold);
    ExpectTrue(fold->investigate("bell under the trough"));
    ExpectEq("started", Player->questState(QuestPath));

    move_object(Player, gate);
    ExpectTrue(gate->investigate("bent gate"));
    ExpectEq("gate checked", Player->questState(QuestPath));

    move_object(Player, wall);
    ExpectTrue(wall->investigate("wool snag"));
    ExpectEq("wool traced", Player->questState(QuestPath));

    move_object(Player, fold);
    ExpectTrue(fold->investigate("bell under the trough"));
    ExpectEq("bell found", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void ReturningTheBellCompletesTheAssignmentAndTheBrambleIsHarvestable()
{
    string statistics;
    object quest = load_object(QuestPath);
    object resident = clone_object(
        "/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/characters/shepherd.c");
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/quests/resident-events.c");
    object room = clone_object(
        "/lib/tests/support/environment/harvestRoom.c");
    object fold = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/2x2.c");

    ExpectTrue(Player->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(Player, "inspectGate"));
    ExpectTrue(quest->receiveEvent(Player, "followWool"));
    ExpectTrue(quest->receiveEvent(Player, "findBell"));
    move_object(Player, room);
    move_object(resident, room);
    ExpectTrue(events->receiveEvent(resident, "returnFoldBell", Player));
    ExpectTrue(Player->questIsCompleted(QuestPath));

    move_object(Player, fold);
    statistics = fold->harvestStatistics(Player, "blackberry");
    ExpectTrue(strstr(statistics, "Name: Blackberry") >= 0);

    destruct(resident);
    destruct(room);
}
