//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail east-west");
    setShortDescription("Buyers compare iron bars at a bench beneath canvas");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/furniture/bench.c", "south");
    addExit("west", "/areas/eledhel/vargath-keep/canyon/0x4.c");
    addExit("east", "/areas/eledhel/vargath-keep/canyon/2x4.c");
}
