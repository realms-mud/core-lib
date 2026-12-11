//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The old boundary oak shades the north lane.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/8x0.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/10x0.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/9x1.c");
}
