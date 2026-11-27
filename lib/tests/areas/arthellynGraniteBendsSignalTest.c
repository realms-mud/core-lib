//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object OtherPlayer;
object SignalShelf;
object Signaler;

private string RegionPath =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/region.c";
private string QuestPath =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "quests/bend-signal.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("granitebends");
    SignalShelf = clone_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x8.c");
    Signaler = present("mairen thal", SignalShelf);
    move_object(Player, SignalShelf);
    set_this_player(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(OtherPlayer))
    {
        destruct(OtherPlayer);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(SignalShelf))
    {
        destruct(SignalShelf);
    }
}

/////////////////////////////////////////////////////////////////////////////
void TheSignalShelfIsAnExplorableRoadsideBranch()
{
    object region = load_object(RegionPath);
    object road = region->getEnvironment("12x8");
    object entry = region->getEnvironment("13x8");
    object slate = region->getEnvironment("14x8");
    object shelter = region->getEnvironment("15x8");
    object lowerTurn = region->getEnvironment("15x9");
    object staff = region->getEnvironment("16x9");

    ExpectTrue(objectp(Signaler));
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "arthellyn-granite-bends/13x8.c",
        road->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "arthellyn-granite-bends/14x8.c",
        entry->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "arthellyn-granite-bends/15x8.c",
        slate->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "arthellyn-granite-bends/15x9.c",
        shelter->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "arthellyn-granite-bends/16x9.c",
        lowerTurn->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "arthellyn-granite-bends/15x9.c",
        staff->getExitDirections()["default"]["west"]);
}

/////////////////////////////////////////////////////////////////////////////
void MairenCanAssignAndResolveTheSignalSurvey()
{
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/road-signal-events.c");
    object quest = load_object(QuestPath);
    object slate = load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/14x8.c");
    object lowerTurn = load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x9.c");
    object staff = load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/16x9.c");

    ExpectTrue(events->receiveEvent(Signaler, "beginBendSignalSurvey",
        Player));
    ExpectEq("started", Player->questState(QuestPath));
    ExpectFalse(quest->receiveEvent(Player, "checkBlindApproach"));
    slate->investigate("signal code");
    ExpectEq("code checked", Player->questState(QuestPath));
    lowerTurn->investigate("blind approach");
    ExpectEq("approach checked", Player->questState(QuestPath));
    staff->investigate("upper pin");
    ExpectEq("ready", Player->questState(QuestPath));
    ExpectTrue(events->receiveEvent(Signaler, "raiseUpperSignal", Player));
    ExpectTrue(Player->questIsCompleted(QuestPath));
    ExpectEq("signal raised", Player->questState(QuestPath));

    OtherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    OtherPlayer->Name("granitebendssecond");
    move_object(OtherPlayer, SignalShelf);
    ExpectTrue(events->receiveEvent(Signaler, "beginBendSignalSurvey",
        OtherPlayer));
    ExpectTrue(quest->receiveEvent(OtherPlayer, "checkSignalCode"));
    ExpectTrue(quest->receiveEvent(OtherPlayer, "checkBlindApproach"));
    ExpectTrue(quest->receiveEvent(OtherPlayer, "checkUpperPin"));
    ExpectTrue(events->receiveEvent(Signaler, "holdTraffic", OtherPlayer));
    ExpectTrue(OtherPlayer->questIsCompleted(QuestPath));
    ExpectEq("traffic held", OtherPlayer->questState(QuestPath));
}
