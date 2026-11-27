//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
#include <functionlist.h>
inherit "/lib/tests/framework/testFixture.c";

object Player;
object *ExtraPlayers = ({});
object *Rooms = ({});
object *Residents = ({});
string GateBreadQuest =
    "/areas/eledhel/central-rural/quests/gate-bread.c";
string ResidentEvents =
    "/areas/eledhel/central-rural/quests/resident-events.c";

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
        "GateBreadAddsAmaWithoutChangingTheFarmBelt",
        "GateBreadTracksTheCartBeforeOfferingAnOutcome",
        "GateBreadCanFavorTheGateOrPera"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("farmer");
    Player.addCommands();
    Player.colorConfiguration("none");
    ExtraPlayers = ({});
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
    foreach (object player in ExtraPlayers)
    {
        if (objectp(player))
        {
            destruct(player);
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
}

/////////////////////////////////////////////////////////////////////////////
void GateBreadAddsAmaWithoutChangingTheFarmBelt()
{
    object region = load_object("/areas/eledhel/central-rural/region.c");
    object westGate = load_object("/areas/eledhel/central-rural/24x5.c");
    object kitchen = clone_object(
        "/areas/eledhel/central-rural/common-measure/1x1.c");
    int placedRooms = 0;
    int foundAma = 0;

    Rooms += ({ kitchen });
    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping cell = region->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                placedRooms++;
            }
        }
    }
    ExpectEq(25, placedRooms);
    ExpectEq("/areas/eledhel/central-city/0x5.c",
        westGate->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/central-rural/23x5.c",
        westGate->getExitDirections()["default"]["west"]);

    move_object(Player, kitchen);
    foreach (object resident in all_inventory(kitchen))
    {
        if (resident != Player &&
            function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc() && resident->id("Ama"))
        {
            foundAma++;
            Residents += ({ resident });
        }
    }
    ExpectEq(1, foundAma);
}

/////////////////////////////////////////////////////////////////////////////
void GateBreadTracksTheCartBeforeOfferingAnOutcome()
{
    object kitchen = clone_object(
        "/areas/eledhel/central-rural/common-measure/1x1.c");
    object stand = clone_object("/areas/eledhel/central-rural/23x6.c");
    object ama;
    object pera;
    object events = load_object(ResidentEvents);
    int foundAma = 0;
    int foundPera = 0;

    Rooms += ({ kitchen, stand });
    move_object(Player, kitchen);
    foreach (object resident in all_inventory(kitchen))
    {
        if (resident != Player &&
            function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc() && resident->id("Ama"))
        {
            ama = resident;
            Residents += ({ resident });
            foundAma++;
        }
    }
    ExpectEq(1, foundAma);
    if (objectp(ama))
    {
        ExpectTrue(events->receiveEvent(ama, "beginGateBread", Player));
    }
    ExpectEq("started", Player->questState(GateBreadQuest));

    move_object(Player, stand);
    foreach (object resident in all_inventory(stand))
    {
        if (resident != Player &&
            function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc() && resident->id("Pera"))
        {
            pera = resident;
            Residents += ({ resident });
            foundPera++;
        }
    }
    ExpectEq(1, foundPera);
    if (objectp(pera))
    {
        ExpectTrue(events->receiveEvent(
            pera, "findCartTrouble", Player));
    }
    ExpectEq("ready", Player->questState(GateBreadQuest));
    ExpectFalse(load_object(GateBreadQuest)->receiveEvent(
        Player, "findCartTrouble"));
}

/////////////////////////////////////////////////////////////////////////////
void GateBreadCanFavorTheGateOrPera()
{
    object quest = load_object(GateBreadQuest);
    object stand = clone_object("/areas/eledhel/central-rural/23x6.c");
    object events = load_object(ResidentEvents);
    object secondPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    object pera;
    int foundPera = 0;

    Rooms += ({ stand });
    ExtraPlayers += ({ secondPlayer });
    secondPlayer.Name("traveler");
    secondPlayer.addCommands();
    secondPlayer.colorConfiguration("none");
    move_object(Player, stand);
    move_object(secondPlayer, stand);
    foreach (object resident in all_inventory(stand))
    {
        if (resident != Player && resident != secondPlayer &&
            function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc() && resident->id("Pera"))
        {
            pera = resident;
            Residents += ({ resident });
            foundPera++;
        }
    }
    ExpectEq(1, foundPera);

    ExpectTrue(Player->beginQuest(GateBreadQuest));
    ExpectFalse(quest->receiveEvent(Player, "helpPera"));
    if (objectp(pera))
    {
        ExpectTrue(events->receiveEvent(
            pera, "findCartTrouble", Player));
        ExpectTrue(events->receiveEvent(pera, "helpPera", Player));
    }
    ExpectEq("help Pera", Player->questState(GateBreadQuest));
    ExpectTrue(quest->questSucceeded(Player));

    ExpectTrue(secondPlayer->beginQuest(GateBreadQuest));
    if (objectp(pera))
    {
        ExpectTrue(events->receiveEvent(
            pera, "findCartTrouble", secondPlayer));
        ExpectTrue(events->receiveEvent(
            pera, "hurryToGate", secondPlayer));
    }
    ExpectEq("hurry to gate", secondPlayer->questState(GateBreadQuest));
    ExpectTrue(quest->questSucceeded(secondPlayer));
}
