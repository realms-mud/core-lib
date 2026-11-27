//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/environment/eledhelCountrysideTest.c";

private string questPath =
    "/areas/eledhel/northern-city/museum/quests/"
    "weeping-figurehead.c";
private string eventsPath =
    "/areas/eledhel/northern-city/museum/quests/"
    "weeping-figurehead-events.c";

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    selectTestMethods(({
        "MuseumHasFourRoomsAndKeepsItsCivicLinks",
        "MuseumHasOsricWithLegacyIdentityAndGrubb",
        "FigureheadInvestigationRevealsTheCrackedSkylight",
        "FigureheadInvestigationOffersBothOutcomes"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Region = 0;
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Harvested = ({});
    Spawned = ({});
}

/////////////////////////////////////////////////////////////////////////////
void MuseumHasFourRoomsAndKeepsItsCivicLinks()
{
    object region = load_object(
        "/areas/eledhel/northern-city/northern-city.c");
    object entrance = load_object(
        "/areas/eledhel/northern-city/museum/0x0.c");
    object history = load_object(
        "/areas/eledhel/northern-city/museum/1x0.c");
    object harbor = load_object(
        "/areas/eledhel/northern-city/museum/2x0.c");
    object roofWalk = load_object(
        "/areas/eledhel/northern-city/museum/2x1.c");

    ExpectEq(25, region->xDimension());
    ExpectEq(10, region->yDimension());
    ExpectEq("/areas/eledhel/northern-city/17x8.c",
        entrance->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/under-city/museum-branch/17x8.c",
        entrance->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/eledhel/northern-city/museum/1x0.c",
        entrance->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/northern-city/museum/0x0.c",
        history->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/northern-city/museum/2x0.c",
        history->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/northern-city/museum/1x0.c",
        harbor->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/northern-city/museum/2x1.c",
        harbor->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/eledhel/northern-city/museum/2x0.c",
        roofWalk->getExitDirections()["default"]["down"]);
    ExpectTrue(harbor->isEnvironmentalElement("ship's figurehead"));
}

/////////////////////////////////////////////////////////////////////////////
void MuseumHasOsricWithLegacyIdentityAndGrubb()
{
    object entrance = clone_object(
        "/areas/eledhel/northern-city/museum/0x0.c");
    object roofWalk = clone_object(
        "/areas/eledhel/northern-city/museum/2x1.c");
    int curators = 0;
    int porters = 0;

    Harvested += ({ entrance, roofWalk });
    move_object(Player, entrance);
    foreach (object resident in all_inventory(entrance))
    {
        if (resident != Player && resident->id("Osric Fallow"))
        {
            curators++;
            ExpectTrue(resident->id("Mereth"));
            ExpectTrue(resident->hasTopic("harbor displays") > -1);
            Spawned += ({ resident });
        }
    }

    move_object(Player, roofWalk);
    foreach (object resident in all_inventory(roofWalk))
    {
        if (resident != Player && resident->id("Grubb"))
        {
            porters++;
            ExpectTrue(resident->id("night porter"));
            ExpectTrue(resident->hasTopic("storm watch") > -1);
            ExpectTrue(resident->hasTopic("salt spray") > -1);
            Spawned += ({ resident });
        }
    }

    ExpectEq(1, curators);
    ExpectEq(1, porters);
}

/////////////////////////////////////////////////////////////////////////////
void FigureheadInvestigationRevealsTheCrackedSkylight()
{
    object roofWalk = clone_object(
        "/areas/eledhel/northern-city/museum/2x1.c");
    object grubb;
    object events = load_object(eventsPath);

    Harvested += ({ roofWalk });
    move_object(Player, roofWalk);
    foreach (object resident in all_inventory(roofWalk))
    {
        if (resident != Player && resident->id("Grubb"))
        {
            grubb = resident;
            Spawned += ({ resident });
        }
    }

    ExpectTrue(roofWalk->isEnvironmentalElement("cracked skylight"));
    ExpectTrue(roofWalk->isEnvironmentalElement("salt spray"));
    ExpectTrue(objectp(grubb));
    if (objectp(grubb))
    {
        ExpectTrue(events->receiveEvent(
            grubb, "beginWeepingFigurehead", Player));
        ExpectTrue(events->receiveEvent(
            grubb, "watchThroughStorm", Player));
        ExpectTrue(events->receiveEvent(
            grubb, "inspectSkylight", Player));
    }
    ExpectEq("cause found", Player->questState(questPath));
}

/////////////////////////////////////////////////////////////////////////////
void FigureheadInvestigationOffersBothOutcomes()
{
    object events = load_object(eventsPath);
    object roofWalk = clone_object(
        "/areas/eledhel/northern-city/museum/2x1.c");
    object entrance = clone_object(
        "/areas/eledhel/northern-city/museum/0x0.c");
    object grubb;
    object curator;
    object preservingPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    object preservingRoof = clone_object(
        "/areas/eledhel/northern-city/museum/2x1.c");
    object preservingEntrance = clone_object(
        "/areas/eledhel/northern-city/museum/0x0.c");
    object preservingGrubb;
    object preservingCurator;

    Harvested += ({
        roofWalk, entrance, preservingPlayer, preservingRoof,
        preservingEntrance
    });
    preservingPlayer.Name("another visitor");
    preservingPlayer.addCommands();
    preservingPlayer.colorConfiguration("none");

    move_object(Player, roofWalk);
    foreach (object resident in all_inventory(roofWalk))
    {
        if (resident != Player && resident->id("Grubb"))
        {
            grubb = resident;
            Spawned += ({ resident });
        }
    }
    if (objectp(grubb))
    {
        events->receiveEvent(grubb, "beginWeepingFigurehead", Player);
        events->receiveEvent(grubb, "watchThroughStorm", Player);
        events->receiveEvent(grubb, "inspectSkylight", Player);
    }
    move_object(Player, entrance);
    foreach (object resident in all_inventory(entrance))
    {
        if (resident != Player && resident->id("Osric Fallow"))
        {
            curator = resident;
            Spawned += ({ resident });
        }
    }
    ExpectTrue(objectp(curator));
    if (objectp(curator))
    {
        ExpectTrue(curator->hasTopic("repair skylight") > -1);
        ExpectTrue(curator->hasTopic("preserve figurehead") > -1);
        ExpectTrue(events->receiveEvent(
            curator, "repairSkylight", Player));
    }
    ExpectEq("skylight repaired", Player->questState(questPath));
    ExpectTrue(Player->questIsCompleted(questPath));

    move_object(preservingPlayer, preservingRoof);
    foreach (object resident in all_inventory(preservingRoof))
    {
        if (resident != preservingPlayer && resident->id("Grubb"))
        {
            preservingGrubb = resident;
            Spawned += ({ resident });
        }
    }
    if (objectp(preservingGrubb))
    {
        events->receiveEvent(
            preservingGrubb, "beginWeepingFigurehead", preservingPlayer);
        events->receiveEvent(
            preservingGrubb, "watchThroughStorm", preservingPlayer);
        events->receiveEvent(
            preservingGrubb, "inspectSkylight", preservingPlayer);
    }
    move_object(preservingPlayer, preservingEntrance);
    foreach (object resident in all_inventory(preservingEntrance))
    {
        if (resident != preservingPlayer && resident->id("Osric Fallow"))
        {
            preservingCurator = resident;
            Spawned += ({ resident });
        }
    }
    ExpectTrue(objectp(preservingCurator));
    if (objectp(preservingCurator))
    {
        ExpectTrue(events->receiveEvent(
            preservingCurator, "preserveFigurehead", preservingPlayer));
    }
    ExpectEq("attraction preserved",
        preservingPlayer->questState(questPath));
    ExpectTrue(preservingPlayer->questIsCompleted(questPath));
}
