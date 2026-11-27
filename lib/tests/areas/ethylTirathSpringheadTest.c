//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Environment;
object Resident;
object OtherPlayer;
string QuestPath =
    "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/"
    "quests/spring-bank.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("springheadtest");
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
    if (objectp(OtherPlayer))
    {
        destruct(OtherPlayer);
    }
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
void ErienCanAssignTheSpringBankSurvey()
{
    Resident = clone_object(
        "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/"
        "characters/erien-pell.c");
    move_object(Resident, Environment);

    object events = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/quests/resident-events.c");

    ExpectTrue(events->receiveEvent(Resident,
        "beginSpringBankSurvey", Player));
    ExpectEq("started", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void SpringheadBranchConnectsToTheMeadowPath()
{
    object region = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/region.c");
    object threshingFloor = region->getEnvironment("8x7");
    object path = region->getEnvironment("8x6");
    object spring = region->getEnvironment("7x6");
    object lowerBank = region->getEnvironment("7x5");
    object boundaryPath = region->getEnvironment("8x5");

    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/8x6.c",
        threshingFloor->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/8x7.c",
        path->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/7x6.c",
        path->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/7x5.c",
        spring->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/7x6.c",
        lowerBank->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/8x5.c",
        lowerBank->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/8x4.c",
        boundaryPath->getExitDirections()["default"]["north"]);
}

/////////////////////////////////////////////////////////////////////////////
void MeadowRootBedsOfferASeasonalHarvest()
{
    object rootBeds = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/11x1.c");
    move_object(Player, rootBeds);

    string statistics = rootBeds->harvestStatistics(Player, "carrot");
    ExpectTrue(strstr(statistics, "Name: Carrot") >= 0);
    ExpectTrue(strstr(statistics, "season is autumn") >= 0);
}

/////////////////////////////////////////////////////////////////////////////
void TheSurveyRequiresBothOrderedSpringClues()
{
    object quest = load_object(QuestPath);
    object spring = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/7x6.c");
    object lowerBank = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/7x5.c");

    ExpectTrue(Player->beginQuest(QuestPath));
    ExpectFalse(quest->receiveEvent(Player, "inspectLowerBank"));
    ExpectTrue(spring->investigate("spring lip"));
    ExpectEq("source checked", Player->questState(QuestPath));
    ExpectTrue(lowerBank->investigate("lower bank"));
    ExpectEq("bank checked", Player->questState(QuestPath));
    ExpectTrue(quest->receiveEvent(Player, "reportSpringBank"));
    ExpectEq("ready", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void ErienCanResolveTheSurveyWithEitherPracticalRemedy()
{
    Resident = clone_object(
        "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/"
        "characters/erien-pell.c");
    move_object(Resident, Environment);
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/quests/resident-events.c");
    object quest = load_object(QuestPath);
    object spring = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/7x6.c");
    object lowerBank = load_object(
        "/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/7x5.c");

    ExpectTrue(events->receiveEvent(Resident,
        "beginSpringBankSurvey", Player));
    ExpectTrue(spring->investigate("spring lip"));
    ExpectTrue(lowerBank->investigate("lower bank"));
    ExpectTrue(events->receiveEvent(Resident, "reportSpringBank", Player));
    ExpectTrue(events->receiveEvent(Resident, "moveSpringTrough", Player));
    ExpectTrue(Player->questIsCompleted(QuestPath));

    OtherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    OtherPlayer->Name("springheadtest2");
    move_object(OtherPlayer, Environment);
    ExpectTrue(events->receiveEvent(Resident,
        "beginSpringBankSurvey", OtherPlayer));
    ExpectTrue(quest->receiveEvent(OtherPlayer, "inspectSpringSource"));
    ExpectTrue(quest->receiveEvent(OtherPlayer, "inspectLowerBank"));
    ExpectTrue(events->receiveEvent(Resident,
        "reportSpringBank", OtherPlayer));
    ExpectTrue(events->receiveEvent(Resident,
        "rotateSpringGrazing", OtherPlayer));
    ExpectTrue(OtherPlayer->questIsCompleted(QuestPath));
}
