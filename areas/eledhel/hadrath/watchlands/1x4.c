//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The western field lane follows a low dry-stone wall.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/0x4.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/2x4.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/1x3.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/1x5.c");
    addRandomCreature(({ "red fox", "white-tail deer" }));
}
