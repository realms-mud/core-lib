//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The watch road turns beside an old ash stand.");
    addDecorator("village road T-east");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("east", "/areas/eledhel/hadrath/watchlands/1x4.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/0x3.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/0x5.c");
    addRandomCreature(({ "red squirrel", "raven", "groundhog" }));
}
