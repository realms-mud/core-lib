//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/tundra.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/objects/packing-crate.c", "north");
    addItem("/lib/environment/items/objects/woodpile.c", "south");
    addDecorator("forest trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/11x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/9x3.c");
}
