//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("Maereth checks the barley rows by the field gate.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addObject("/areas/eledhel/hadrath/characters/maereth.c");
    addExit("west", "/areas/eledhel/hadrath/watchlands/5x1.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/7x1.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/6x0.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/6x2.c");
}
