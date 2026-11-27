//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/bluff.c", "east");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addDecorator("forest trail north-west");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/16x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/15x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/17x2.c");
}
