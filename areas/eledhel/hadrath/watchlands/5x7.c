//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A spring-fed runnel joins the brook below the fields.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/4x7.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/6x7.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/5x6.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/5x8.c");
    addRandomCreature(({ "beaver", "muskrat" }));
}
