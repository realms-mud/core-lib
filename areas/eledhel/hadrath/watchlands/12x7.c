//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A faint orange stain marks the gravel at the ford.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/11x7.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/13x7.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/12x6.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/12x8.c");
    addRandomCreature(({ "muskrat", "coyote" }));
}
