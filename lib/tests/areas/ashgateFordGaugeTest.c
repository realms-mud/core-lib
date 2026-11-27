//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Resident;
object Environment;
string QuestPath =
    "/areas/northern-road/ethyl-corridor/ashgate-ford/quests/ford-gauge.c";
string ResidentPath =
    "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/"
    "characters/tarin-venn.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("ashgatefordtest");
    Player->addCommands();
    Environment = clone_object(
        "/lib/tests/support/environment/harvestRoom.c");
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
void FordhouseConnectsToTheFordAndItsRooms()
{
    object region = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/region.c");
    object ford = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/ford-stones.c");
    object threshold = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x0.c");
    object gaugeRoom = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x1.c");
    object marksRoom = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/13x1.c");

    ExpectTrue(objectp(region->getEnvironment("21x5")));
    ExpectTrue(objectp(region->getEnvironment("21x6")));
    ExpectTrue(objectp(region->getEnvironment("22x6")));
    ExpectEq("/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/"
        "12x0.c",
        ford->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/ashgate-ford/stream/"
        "ford-stones.c", threshold->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/"
        "13x1.c", gaugeRoom->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/"
        "12x1.c", marksRoom->getExitDirections()["default"]["west"]);
}

/////////////////////////////////////////////////////////////////////////////
void GaugeQuestRequiresEachDiscoveryBeforeAResolution()
{
    Resident = clone_object(ResidentPath);
    move_object(Resident, Environment);
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/quests/"
        "resident-events.c");
    object quest = load_object(QuestPath);

    ExpectTrue(events->receiveEvent(Resident, "ashgateBeginGauge", Player));
    ExpectEq("started", Player->questState(QuestPath));
    ExpectFalse(quest->receiveEvent(Player, "resetGaugeMarker"));

    object gaugeRoom = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x1.c");
    object marksRoom = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/13x1.c");
    move_object(Player, gaugeRoom);
    ExpectTrue(gaugeRoom->investigate("old gauge"));
    ExpectEq("pin checked", Player->questState(QuestPath));
    move_object(Player, marksRoom);
    ExpectTrue(marksRoom->investigate("silt line"));
    ExpectEq("silt checked", Player->questState(QuestPath));
    ExpectTrue(marksRoom->investigate("repair slate"));
    ExpectEq("ready", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void GaugeFindingsCanResetTheMarker()
{
    Resident = clone_object(ResidentPath);
    move_object(Resident, Environment);
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/quests/"
        "resident-events.c");
    object quest = load_object(QuestPath);

    ExpectTrue(events->receiveEvent(Resident, "ashgateBeginGauge", Player));
    ExpectTrue(quest->receiveEvent(Player, "inspectOldGauge"));
    ExpectTrue(quest->receiveEvent(Player, "inspectSiltLine"));
    ExpectTrue(quest->receiveEvent(Player, "readRepairSlate"));
    ExpectTrue(events->receiveEvent(Resident, "resetGaugeMarker", Player));
    ExpectTrue(Player->questIsCompleted(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void GaugeFindingsCanPostAHighWaterWarning()
{
    Resident = clone_object(ResidentPath);
    move_object(Resident, Environment);
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/quests/"
        "resident-events.c");
    object quest = load_object(QuestPath);

    ExpectTrue(events->receiveEvent(Resident, "ashgateBeginGauge", Player));
    ExpectTrue(quest->receiveEvent(Player, "inspectOldGauge"));
    ExpectTrue(quest->receiveEvent(Player, "inspectSiltLine"));
    ExpectTrue(quest->receiveEvent(Player, "readRepairSlate"));
    ExpectTrue(events->receiveEvent(Resident,
        "postHighWaterWarning", Player));
    ExpectTrue(Player->questIsCompleted(QuestPath));
}
