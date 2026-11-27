//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

private string QuestPath =
    "/areas/northern-road/north-gate/lead-cut/quests/"
    "lead-on-the-roofs.c";
private string *SiteRooms = ({
    "/areas/northern-road/north-gate/lead-cut/0x0.c",
    "/areas/northern-road/north-gate/lead-cut/1x0.c",
    "/areas/northern-road/north-gate/lead-cut/2x0.c",
    "/areas/northern-road/north-gate/lead-cut/3x0.c",
    "/areas/northern-road/north-gate/lead-cut/1x1.c",
    "/areas/northern-road/north-gate/lead-cut/2x1.c",
    "/areas/northern-road/north-gate/lead-cut/3x1.c"
});
private mapping OppositeDirection = ([
    "north":"south",
    "south":"north",
    "east":"west",
    "west":"east"
]);

object Player;
object OtherPlayer;
object *Rooms = ({});
object *Residents = ({});

/////////////////////////////////////////////////////////////////////////////
private int registeredRoomCount(object region)
{
    int ret = 0;
    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping coordinate = region->coordinateToMapping(x, y);
            if (mappingp(coordinate) && coordinate["is placed"])
            {
                ret++;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("leadcutfirst");
    OtherPlayer = clone_object("/lib/tests/support/services/mockPlayer.c");
    OtherPlayer->Name("leadcutsecond");
    Rooms = ({});
    Residents = ({});
}

/////////////////////////////////////////////////////////////////////////////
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
    if (objectp(OtherPlayer))
    {
        destruct(OtherPlayer);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void progressLeadEvidence(object player, object outfall,
    object cache)
{
    move_object(player, outfall);
    set_this_player(player);
    ExpectTrue(outfall->investigate("outfall grate"));
    ExpectEq("outfall cleared", player->questState(QuestPath));

    move_object(player, cache);
    set_this_player(player);
    ExpectTrue(cache->investigate("roof-lead cache"));
    ExpectEq("cache found", player->questState(QuestPath));
}

/////////////////////////////////////////////////////////////////////////////
void LeadCutHasSevenRoomsAndReciprocalConnections()
{
    object region = clone_object(
        "/areas/northern-road/north-gate/lead-cut/region.c");

    ExpectEq(7, registeredRoomCount(region));
    foreach (string roomPath in SiteRooms)
    {
        object room = load_object(roomPath);
        mapping exits = room->getExitDirections()["default"];
        foreach (string direction in m_indices(exits))
        {
            object destination = load_object(exits[direction]);
            ExpectEq(roomPath,
                destination->getExitDirections()["default"][
                    OppositeDirection[direction]], roomPath);
        }
    }
    destruct(region);
}

/////////////////////////////////////////////////////////////////////////////
void LeadCutAttachesWithoutChangingNorthGateRoomCount()
{
    object region = clone_object(
        "/areas/northern-road/north-gate/region.c");
    object gateRoom = load_object(
        "/areas/northern-road/north-gate/12x5.c");
    object outfall = load_object(SiteRooms[0]);

    ExpectEq(93, registeredRoomCount(region));
    ExpectEq(SiteRooms[0],
        gateRoom->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/northern-road/north-gate/12x5.c",
        outfall->getExitDirections()["default"]["north"]);
    destruct(region);
}

/////////////////////////////////////////////////////////////////////////////
void LeadCutWarnsBeforeTheFloodedCrawlAndShowsTheCache()
{
    object siltChamber = load_object(
        "/areas/northern-road/north-gate/lead-cut/1x0.c");
    object floodedCrawl = load_object(
        "/areas/northern-road/north-gate/lead-cut/2x1.c");
    object inlet = load_object(
        "/areas/northern-road/north-gate/lead-cut/1x1.c");
    object dryVault = load_object(
        "/areas/northern-road/north-gate/lead-cut/3x1.c");
    object outfall = load_object(SiteRooms[0]);
    object cache = load_object(SiteRooms[3]);

    ExpectTrue(strstr(outfall->short(), "outfall") >= 0);
    ExpectTrue(strstr(siltChamber->short(), "flooded crawl") >= 0);
    ExpectTrue(strstr(siltChamber->short(), "sluice is opened") >= 0);
    ExpectTrue(strstr(inlet->short(), "flooded crawl") >= 0);
    ExpectTrue(strstr(dryVault->short(), "flooded crawl") >= 0);
    ExpectTrue(strstr(floodedCrawl->short(), "dangerous") >= 0);
    ExpectTrue(strstr(cache->short(), "roof lead") >= 0);
    ExpectTrue(strstr(cache->short(), "copper flashing") >= 0);
}

/////////////////////////////////////////////////////////////////////////////
void LeadOnTheRoofsOffersPlayerSpecificOutcomes()
{
    object sourceRoom = clone_object(
        "/areas/northern-road/north-gate/4x5.c");
    object outfall = clone_object(SiteRooms[0]);
    object cache = clone_object(SiteRooms[3]);
    object edwyNook = clone_object(SiteRooms[2]);
    object daereth = present("daereth", sourceRoom);
    object edwy = present("edwy pruett", edwyNook);
    object events = load_object(
        "/areas/northern-road/north-gate/lead-cut/quests/"
        "resident-events.c");
    object quest = load_object(QuestPath);

    Rooms += ({ sourceRoom, outfall, cache, edwyNook });
    Residents += ({ daereth, edwy });
    move_object(Player, sourceRoom);
    move_object(OtherPlayer, sourceRoom);

    ExpectTrue(events->receiveEvent(daereth,
        "northGateBeginLeadOnRoofs", Player));
    ExpectTrue(events->receiveEvent(daereth,
        "northGateBeginLeadOnRoofs", OtherPlayer));
    progressLeadEvidence(Player, outfall, cache);
    progressLeadEvidence(OtherPlayer, outfall, cache);

    move_object(Player, edwyNook);
    ExpectTrue(events->receiveEvent(edwy, "turnEdwyIn", Player));
    ExpectTrue(Player->questIsCompleted(QuestPath));
    ExpectEq("Edwy turned in", Player->questState(QuestPath));
    ExpectEq("cache found", OtherPlayer->questState(QuestPath));
    ExpectFalse(OtherPlayer->questIsCompleted(QuestPath));

    move_object(OtherPlayer, edwyNook);
    ExpectTrue(events->receiveEvent(edwy, "tradeForIanto", OtherPlayer));
    ExpectTrue(OtherPlayer->questIsCompleted(QuestPath));
    ExpectEq("Ianto Wick named", OtherPlayer->questState(QuestPath));
    ExpectEq("Edwy turned in", Player->questState(QuestPath));
    ExpectTrue(quest->questSucceeded(Player));
    ExpectTrue(quest->questSucceeded(OtherPlayer));
}
