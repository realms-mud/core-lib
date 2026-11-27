//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/crafts/compost-heap.c", "south");
    addDecorator("village road intersection");
    addObject("/areas/northern-road/ethyl-corridor/"
        "willowstone-north-farmlands/characters/shepherd.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/4x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/5x3.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/4x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/3x3.c");
}
