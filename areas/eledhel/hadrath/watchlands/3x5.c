//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("A grazing path follows the brook's first bend.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/2x5.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/4x5.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/3x4.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/3x6.c");
    addRandomCreature(({ "coyote", "groundhog" }));
}
