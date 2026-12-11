//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail T-south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/trees/birch-stand.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "northwest");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/12x2.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/13x1.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/11x1.c");
}
