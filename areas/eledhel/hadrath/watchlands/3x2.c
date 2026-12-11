//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("A ridge path skirts the exposed pasture shoulder.");
    addDecorator("village road intersection");
    addExit("down", "/areas/eledhel/hadrath/west-watchtower/0x1.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/2x2.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/4x2.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/3x1.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/3x3.c");
}
