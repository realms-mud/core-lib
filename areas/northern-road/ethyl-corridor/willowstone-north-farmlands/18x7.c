//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addItem("/lib/environment/items/furniture/bench.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x7.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/19x7.c");
}
