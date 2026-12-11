//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/trees/fir-stand.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addDecorator("village road T-north");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/16x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/15x3.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/17x3.c");
}
