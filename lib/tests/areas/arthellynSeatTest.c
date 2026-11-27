//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Corven;
object LiftRoom;
object CounterweightRoom;
object RailRoom;
object SpringLedge;

private string QuestPath = "/areas/arthellyn/quests/lifts-last-pin.c";
private string EventsPath = "/areas/arthellyn/quests/lift-repair-events.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("arthellynseat");
    LiftRoom = clone_object("/areas/arthellyn/lift-interior/0x0.c");
    CounterweightRoom =
        clone_object("/areas/arthellyn/lift-interior/1x1.c");
    RailRoom = clone_object("/areas/arthellyn/lift-interior/0x1.c");
    SpringLedge = clone_object("/areas/arthellyn/grounds/17x2.c");
    Corven = present("corven", LiftRoom);
    move_object(Player, LiftRoom);
    set_this_player(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(Corven))
    {
        destruct(Corven);
    }
    if (objectp(LiftRoom))
    {
        destruct(LiftRoom);
    }
    if (objectp(CounterweightRoom))
    {
        destruct(CounterweightRoom);
    }
    if (objectp(RailRoom))
    {
        destruct(RailRoom);
    }
    if (objectp(SpringLedge))
    {
        destruct(SpringLedge);
    }
}

/////////////////////////////////////////////////////////////////////////////
void TheSeatKeepsItsLevelsAndRoadGates()
{
    object grounds = load_object("/areas/arthellyn/grounds/region.c");
    object keep = load_object("/areas/arthellyn/keep-interior/region.c");
    object lift = load_object("/areas/arthellyn/lift-interior/region.c");
    object lord = clone_object(
        "/areas/arthellyn/characters/lord-tirian.c");

    ExpectEq(8, grounds->regionLevel());
    ExpectEq(8, keep->regionLevel());
    ExpectEq(8, lift->regionLevel());
    ExpectEq(25, grounds->xDimension());
    ExpectEq(10, grounds->yDimension());
    ExpectTrue(objectp(grounds->getEnvironment("17x2")));
    ExpectTrue(objectp(keep->getEnvironment("1x2")));
    ExpectTrue(objectp(lift->getEnvironment("1x1")));
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "arthellyn-approaches/12x0.c",
        grounds->getEnvironment("0x4")->getExitDirections()
        ["default"]["south"]);
    ExpectEq("/areas/northern-road/ethyl-corridor/"
        "arthellyn-granite-bends/12x9.c",
        grounds->getEnvironment("24x4")->getExitDirections()
        ["default"]["north"]);
    ExpectEq("maegenstryd", lord->Race());
    ExpectEq("aegis guard", lord->persona());
    destruct(lord);
}

/////////////////////////////////////////////////////////////////////////////
void TheLiftRepairFollowsVisibleEvidenceAndOffersTwoResolutions()
{
    object events = load_object(EventsPath);

    ExpectTrue(objectp(Corven));
    ExpectTrue(events->receiveEvent(Corven, "beginLiftPinRepair", Player));
    ExpectEq("started", Player->questState(QuestPath));

    move_object(Player, CounterweightRoom);
    set_this_player(Player);
    ExpectTrue(CounterweightRoom->investigate("counterweight drift"));
    ExpectEq("weight checked", Player->questState(QuestPath));

    move_object(Player, RailRoom);
    set_this_player(Player);
    ExpectTrue(RailRoom->investigate("guide rail grit"));
    ExpectEq("rail checked", Player->questState(QuestPath));

    move_object(Player, SpringLedge);
    set_this_player(Player);
    ExpectTrue(SpringLedge->investigate("brown silt seam"));
    ExpectEq("source checked", Player->questState(QuestPath));

    move_object(Player, LiftRoom);
    ExpectTrue(events->receiveEvent(Corven, "flushAndReplace", Player));
    ExpectTrue(Player->questIsCompleted(QuestPath));
    ExpectEq("lift repaired", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void ThePinOnlyChoiceRecordsTheUnclearedRail()
{
    object events = load_object(EventsPath);

    ExpectTrue(events->receiveEvent(Corven, "beginLiftPinRepair", Player));
    move_object(Player, CounterweightRoom);
    set_this_player(Player);
    CounterweightRoom->investigate("counterweight drift");
    move_object(Player, RailRoom);
    set_this_player(Player);
    RailRoom->investigate("guide rail grit");
    move_object(Player, SpringLedge);
    set_this_player(Player);
    SpringLedge->investigate("brown silt seam");
    move_object(Player, LiftRoom);

    ExpectTrue(events->receiveEvent(Corven, "replacePinOnly", Player));
    ExpectTrue(Player->questIsCompleted(QuestPath));
    ExpectEq("temporary repair", Player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void ResidentsUseTheirCanonicalRacesAndWorkingPersonas()
{
    object harbourHand = clone_object(
        "/areas/arthellyn/characters/harbour-hand.c");
    object nael = clone_object(
        "/areas/northern-road/ethyl-corridor/"
        "arthellyn-southern-headlands/characters/nael-oren.c");
    object dorin = clone_object(
        "/areas/northern-road/ethyl-corridor/"
        "arthellyn-southern-headlands/characters/dorin-rell.c");
    object quartermaster = clone_object(
        "/areas/ethyl-tirath/camp/characters/quartermaster.c");

    ExpectEq("human", harbourHand->Race());
    ExpectEq("fisherman", harbourHand->persona());
    ExpectEq("fisherman", nael->persona());
    ExpectEq("fisherman", dorin->persona());
    ExpectEq("aegis guard", quartermaster->persona());

    destruct(harbourHand);
    destruct(nael);
    destruct(dorin);
    destruct(quartermaster);
}
