//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object OtherPlayer;
object ThirdPlayer;
object SignalShelf;
object QuarryRoom;
object BowlRoom;
object Signaler;
object Wenlo;
object Ferrin;

private string SignalQuest =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "quests/bend-signal.c";
private string LowerPinQuest =
    "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "quests/lower-pin.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("lowerpinfirst");
    SignalShelf = clone_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x8.c");
    Signaler = present("mairen thal", SignalShelf);
    QuarryRoom = clone_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/17x6.c");
    Wenlo = present("wenlo garth", QuarryRoom);
    BowlRoom = clone_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/6x9.c");
    Ferrin = present("ferrin ash", BowlRoom);
    move_object(Player, SignalShelf);
    set_this_player(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(ThirdPlayer))
    {
        destruct(ThirdPlayer);
    }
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
    if (objectp(QuarryRoom))
    {
        destruct(QuarryRoom);
    }
    if (objectp(BowlRoom))
    {
        destruct(BowlRoom);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void completeSignalSurvey(object player, string ending)
{
    object signalEvents = load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/road-signal-events.c");
    object quest = load_object(SignalQuest);

    signalEvents->receiveEvent(Signaler, "beginBendSignalSurvey", player);
    quest->receiveEvent(player, "checkSignalCode");
    quest->receiveEvent(player, "checkBlindApproach");
    quest->receiveEvent(player, "checkUpperPin");
    signalEvents->receiveEvent(Signaler, ending, player);
}

/////////////////////////////////////////////////////////////////////////////
private void prepareLowerPin(object player)
{
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/lower-pin-events.c");

    completeSignalSurvey(player, "raiseUpperSignal");
    events->receiveEvent(Signaler, "beginLowerPin", player);
    load_object(LowerPinQuest)->receiveEvent(player, "findSplitPinHalf");
    load_object(LowerPinQuest)->receiveEvent(player, "matchQuarryPaint");
    load_object(LowerPinQuest)->receiveEvent(player, "recordIlsaTestimony");
    load_object(LowerPinQuest)->receiveEvent(player, "confrontWenlo");
    move_object(player, BowlRoom);
    events->receiveEvent(Ferrin, "forgeLowerPin", player);
    move_object(player, SignalShelf);
}

/////////////////////////////////////////////////////////////////////////////
void TheFollowupRequiresACompletedSignalSurvey()
{
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/lower-pin-events.c");

    ExpectTrue(events->receiveEvent(Signaler, "beginLowerPin", Player));
    ExpectFalse(Player->questIsActive(LowerPinQuest));
}

/////////////////////////////////////////////////////////////////////////////
void EachResolutionRecordsItsOwnOutcome()
{
    object events = load_object(
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "quests/lower-pin-events.c");
    object quest = load_object(LowerPinQuest);

    OtherPlayer = clone_object("/lib/tests/support/services/mockPlayer.c");
    OtherPlayer->Name("lowerpinsecond");
    move_object(OtherPlayer, SignalShelf);
    ThirdPlayer = clone_object("/lib/tests/support/services/mockPlayer.c");
    ThirdPlayer->Name("lowerpinthird");
    move_object(ThirdPlayer, SignalShelf);

    prepareLowerPin(Player);
    ExpectTrue(events->receiveEvent(Signaler, "reportWenlo", Player));
    ExpectTrue(Player->questIsCompleted(LowerPinQuest));
    ExpectEq("wenlo reported", Player->questState(LowerPinQuest));

    prepareLowerPin(OtherPlayer);
    move_object(OtherPlayer, QuarryRoom);
    ExpectTrue(events->receiveEvent(Wenlo, "persuadeConfession",
        OtherPlayer));
    ExpectTrue(OtherPlayer->questIsCompleted(LowerPinQuest));
    ExpectEq("wenlo confessed", OtherPlayer->questState(LowerPinQuest));

    prepareLowerPin(ThirdPlayer);
    ExpectTrue(events->receiveEvent(Signaler, "keepSecret", ThirdPlayer));
    ExpectTrue(ThirdPlayer->questIsCompleted(LowerPinQuest));
    ExpectEq("secret kept", ThirdPlayer->questState(LowerPinQuest));
    ExpectFalse(quest->receiveEvent(ThirdPlayer, "reportWenlo"));
    ExpectTrue(objectp(present("flag primer", Player)));
    ExpectTrue(objectp(present("gray wolf token", Player)));
}
