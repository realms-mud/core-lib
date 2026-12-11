//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail T-south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/landforms/bluff.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "northeast");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/16x3.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/15x2.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/17x2.c");
}
