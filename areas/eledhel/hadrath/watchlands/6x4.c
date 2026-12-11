//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("A weathered post records a patrol's first night watch.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/5x4.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/7x4.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/6x3.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/6x5.c");
}
