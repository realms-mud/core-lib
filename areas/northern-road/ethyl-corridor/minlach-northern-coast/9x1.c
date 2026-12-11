//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/trees/oak-stand.c", "south");
    addItem("/lib/environment/items/marine/barrel-of-water.c", "north");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/10x1.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/8x1.c");
}
