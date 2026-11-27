//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

private string QuestPath =
    "/areas/eledhel/hadrath/quests/false-tally.c";
private object Player;
private object OtherPlayer;
private object *Rooms = ({});
private object *Residents = ({});

void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    OtherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    Player->Name("hadrathrouteone");
    OtherPlayer->Name("hadrathroutetwo");
    Player->addCommands();
    OtherPlayer->addCommands();
    Player->colorConfiguration("none");
    OtherPlayer->colorConfiguration("none");
    Rooms = ({});
    Residents = ({});
}

void CleanUp()
{
    foreach (object resident in Residents)
    {
        if (objectp(resident))
        {
            destruct(resident);
        }
    }
    foreach (object room in Rooms)
    {
        if (objectp(room))
        {
            destruct(room);
        }
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(OtherPlayer))
    {
        destruct(OtherPlayer);
    }
}

private object residentIn(object room, string name)
{
    object found = 0;
    foreach (object inhabitant in all_inventory(room))
    {
        if (inhabitant->id(name))
        {
            found = inhabitant;
        }
    }
    return found;
}

void CountHouseAndLlenadurEvidenceArePlayerSpecific()
{
    object countRoom = clone_object(
        "/areas/eledhel/south-rural-route-10/0x2.c");
    object woolRoom = clone_object(
        "/areas/eledhel/south-rural-route-11/19x2.c");
    object hywel = residentIn(countRoom, "Hywel Dace");
    object jem = residentIn(woolRoom, "Jem Calloway");
    object countConversation = load_object(
        "/areas/eledhel/south-rural-route-10/characters/"
        "hywelConversation.c");
    object woolConversation = load_object(
        "/areas/eledhel/south-rural-route-11/characters/"
        "jemConversation.c");
    object localRoom = clone_object(
        "/areas/eledhel/hadrath/old-muster-ground/1x1.c");
    object madoc = residentIn(localRoom, "Madoc");
    object events = load_object(
        "/areas/eledhel/hadrath/quests/resident-events.c");

    Rooms += ({ countRoom, woolRoom, localRoom });
    Residents += ({ hywel, jem, madoc });
    set_this_player(Player);
    move_object(Player, countRoom);
    move_object(OtherPlayer, woolRoom);

    ExpectTrue(objectp(hywel), "Count House resident is placed");
    ExpectTrue(objectp(jem), "Llenadur record keeper is placed");
    ExpectTrue(objectp(madoc), "Local False Tally step is available");
    ExpectTrue(countConversation->speakMessage(
        "the split tally", Player, hywel));
    ExpectEq("count house evidence", Player->questState(QuestPath));
    ExpectFalse(OtherPlayer->questIsActive(QuestPath));
    ExpectTrue(woolConversation->speakMessage(
        "the Llenadur record", OtherPlayer, jem));
    ExpectEq("llenadur records", OtherPlayer->questState(QuestPath));
    ExpectEq("count house evidence", Player->questState(QuestPath));

    ExpectFalse(events->receiveEvent(hywel, "recordSaltDutyEvidence",
        Player));
    ExpectEq("count house evidence", Player->questState(QuestPath));
    ExpectFalse(Player->questIsActive(
        "/areas/eledhel/south-coast-one/quests/say-his-name.c"));
    ExpectFalse(OtherPlayer->questIsActive(
        "/areas/eledhel/south-coast-one/quests/say-his-name.c"));

    move_object(Player, localRoom);
    ExpectTrue(events->receiveEvent(madoc, "inspectTallyPens", Player));
    ExpectEq("pens found", Player->questState(QuestPath));
    ExpectEq("llenadur records", OtherPlayer->questState(QuestPath));
    move_object(OtherPlayer, localRoom);
    ExpectTrue(events->receiveEvent(madoc,
        "inspectTallyPens", OtherPlayer));
    ExpectEq("pens found", OtherPlayer->questState(QuestPath));
    ExpectEq("pens found", Player->questState(QuestPath));
}
