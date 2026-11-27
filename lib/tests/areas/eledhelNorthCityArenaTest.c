//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
#include <functionlist.h>
inherit "/lib/tests/framework/testFixture.c";

private object Player;
private object *Players = ({});
private object *Rooms = ({});
private object *Residents = ({});
private string Arena = "/areas/eledhel/northern-city/arena/";
private string Ladder =
    "/areas/eledhel/northern-city/arena/quests/arena-ladder.c";
private string Events =
    "/areas/eledhel/northern-city/arena/quests/resident-events.c";

/////////////////////////////////////////////////////////////////////////////
protected void selectTestMethods(string *selectedTests)
{
    ignoreList -= selectedTests;
    foreach (string test in functionlist(this_object(),
        RETURN_FUNCTION_NAME | NAME_INHERITED))
    {
        if (member(selectedTests, test) < 0)
        {
            ignoreList += ({ test });
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    selectTestMethods(({
        "ArenaContainsTwelveRoomsWithReciprocalPaths",
        "ArenaEntranceRemainsConnectedToArenaPark",
        "ArenaLadderIsOptInAndHasSafeOutcomes"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("arena guest");
    Player.addCommands();
    Player.colorConfiguration("none");
    Players = ({});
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
    foreach (object player in Players)
    {
        if (objectp(player))
        {
            destruct(player);
        }
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private int placedRooms(object region)
{
    int count = 0;
    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping coordinate = region->coordinateToMapping(x, y);
            if (mappingp(coordinate) && coordinate["is placed"])
            {
                count++;
            }
        }
    }
    return count;
}

/////////////////////////////////////////////////////////////////////////////
private void expectPath(string from, string direction, string to,
    string reverseDirection)
{
    object source = load_object(from);
    object destination = load_object(to);
    ExpectEq(to, source->getExitDirections()["default"][direction]);
    ExpectEq(from,
        destination->getExitDirections()["default"][reverseDirection]);
}

/////////////////////////////////////////////////////////////////////////////
void ArenaContainsTwelveRoomsWithReciprocalPaths()
{
    object arenaRegion = load_object(Arena + "region.c");
    object hypogeum = load_object(Arena + "hypogeum/region.c");

    ExpectEq(7, placedRooms(arenaRegion), "Arena above ground");
    ExpectEq(5, placedRooms(hypogeum), "Arena hypogeum");
    ExpectEq(12, placedRooms(arenaRegion) + placedRooms(hypogeum));
    ExpectTrue(load_object(Arena + "3x2.c")->violenceIsProhibited());
    ExpectTrue(load_object(Arena + "hypogeum/0x0.c")->
        violenceIsProhibited());
    ExpectTrue(load_object(Arena + "4x4.c")->
        isEnvironmentalElement("champion board"));
    ExpectTrue(load_object(Arena + "hypogeum/2x0.c")->
        isEnvironmentalElement("old claw marks"));

    expectPath(Arena + "3x2.c", "north", Arena + "3x3.c", "south");
    expectPath(Arena + "3x2.c", "down", Arena + "hypogeum/0x0.c", "up");
    expectPath(Arena + "3x3.c", "east", Arena + "4x3.c", "west");
    expectPath(Arena + "4x3.c", "up", Arena + "3x4.c", "down");
    expectPath(Arena + "3x4.c", "east", Arena + "4x4.c", "west");
    expectPath(Arena + "4x4.c", "east", Arena + "5x4.c", "west");
    expectPath(Arena + "hypogeum/0x0.c", "east",
        Arena + "hypogeum/1x0.c", "west");
    expectPath(Arena + "hypogeum/1x0.c", "east",
        Arena + "hypogeum/2x0.c", "west");
    expectPath(Arena + "hypogeum/2x0.c", "east",
        Arena + "hypogeum/3x0.c", "west");
    expectPath(Arena + "hypogeum/3x0.c", "east",
        Arena + "hypogeum/4x0.c", "west");
}

/////////////////////////////////////////////////////////////////////////////
void ArenaEntranceRemainsConnectedToArenaPark()
{
    object arenaRegion = load_object(Arena + "region.c");
    object entry = load_object(Arena + "4x2.c");
    object park = load_object("/areas/eledhel/northern-city/5x7.c");
    mapping entryCoordinate = arenaRegion->coordinateToMapping(4, 2);

    ExpectTrue(entryCoordinate["is placed"]);
    ExpectEq("entry", entryCoordinate["room type"]);
    ExpectEq(Arena + "4x2.c", entryCoordinate["name"]);
    ExpectEq("west", arenaRegion->entryDirection());
    ExpectEq("/areas/eledhel/northern-city/5x7.c",
        arenaRegion->entryPoint());
    ExpectEq("/areas/eledhel/northern-city/5x7.c",
        entry->getExitDirections()["default"]["west"]);
    ExpectTrue(park->isEnvironmentalElement("gladiator ring"));
}

/////////////////////////////////////////////////////////////////////////////
private object createPlayer(string name)
{
    object player = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    player.Name(name);
    player.addCommands();
    player.colorConfiguration("none");
    Players += ({ player });
    return player;
}

/////////////////////////////////////////////////////////////////////////////
private object findResident(object room, string residentName)
{
    object found;
    foreach (object resident in all_inventory(room))
    {
        if (resident != Player &&
            function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc() && resident->id(residentName))
        {
            found = resident;
            Residents += ({ resident });
        }
    }
    return found;
}

/////////////////////////////////////////////////////////////////////////////
private void enterLadder(object player, object hardwin, object events)
{
    move_object(player, environment(hardwin));
    ExpectTrue(events->receiveEvent(hardwin, "beginArenaLadder", player));
    ExpectEq("started", player->questState(Ladder));
}

/////////////////////////////////////////////////////////////////////////////
private void progressToBribe(object player, object hardwin, object events)
{
    enterLadder(player, hardwin, events);
    events->receiveEvent(hardwin, "takeStaffBout", player);
    ExpectEq("staff bout", player->questState(Ladder));
    events->receiveEvent(hardwin, "takeSpearBout", player);
    ExpectEq("spear bout", player->questState(Ladder));
    events->receiveEvent(hardwin, "offerBribe", player);
    ExpectEq("bribe offered", player->questState(Ladder));
}

/////////////////////////////////////////////////////////////////////////////
void ArenaLadderIsOptInAndHasSafeOutcomes()
{
    object officials = clone_object(Arena + "3x2.c");
    object gate = clone_object(Arena + "hypogeum/0x0.c");
    object hardwin = findResident(officials, "Hardwin Vell");
    object kesta = findResident(gate, "Kesta");
    object events = load_object(Events);
    object accepted = createPlayer("accepted entrant");
    object reported = createPlayer("reporting entrant");
    object idle = createPlayer("undecided entrant");

    Rooms += ({ officials, gate });
    ExpectTrue(objectp(hardwin), "Master of the Lists is present");
    ExpectTrue(objectp(kesta), "Kesta is at the fighters' gate");

    move_object(idle, officials);
    ExpectFalse(idle->questIsActive(Ladder));
    events->receiveEvent(hardwin, "takeStaffBout", idle);
    ExpectFalse(idle->questIsActive(Ladder));
    ExpectFalse(idle->isDead());
    ExpectFalse(idle->inCombat());

    progressToBribe(Player, hardwin, events);
    events->receiveEvent(hardwin, "refuseBribe", Player);
    ExpectEq("bribe refused", Player->questState(Ladder));
    events->receiveEvent(hardwin, "takeSwordsmanBout", Player);
    events->receiveEvent(hardwin, "takeFlailBout", Player);
    events->receiveEvent(hardwin, "offerKestaBout", Player);
    ExpectEq("final offered", Player->questState(Ladder));
    move_object(Player, gate);
    events->receiveEvent(kesta, "acceptKestaBout", Player);
    ExpectEq("champion ribbon", Player->questState(Ladder));
    ExpectTrue(load_object(Ladder)->questSucceeded(Player));
    ExpectFalse(Player->isDead());
    ExpectFalse(Player->inCombat());

    progressToBribe(accepted, hardwin, events);
    events->receiveEvent(hardwin, "acceptBribe", accepted);
    ExpectEq("bribe accepted", accepted->questState(Ladder));
    ExpectFalse(load_object(Ladder)->questSucceeded(accepted));
    ExpectFalse(accepted->isDead());
    ExpectFalse(accepted->inCombat());

    progressToBribe(reported, hardwin, events);
    events->receiveEvent(hardwin, "reportBribe", reported);
    ExpectEq("bribe reported", reported->questState(Ladder));
    events->receiveEvent(hardwin, "takeSwordsmanBout", reported);
    events->receiveEvent(hardwin, "takeFlailBout", reported);
    events->receiveEvent(hardwin, "offerKestaBout", reported);
    move_object(reported, gate);
    events->receiveEvent(kesta, "declineKestaBout", reported);
    ExpectEq("ladder complete", reported->questState(Ladder));
    ExpectTrue(load_object(Ladder)->questSucceeded(reported));
    ExpectFalse(reported->isDead());
    ExpectFalse(reported->inCombat());
}
