//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The eastern field lane passes a stone water trough.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/objects/water-trough.c", "east");
    addExit("west", "/areas/eledhel/hadrath/watchlands/17x4.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/19x4.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/18x3.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/18x5.c");
}
