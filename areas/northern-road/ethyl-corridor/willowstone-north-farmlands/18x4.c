//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/water/spring.c", "east");
    addItem("/lib/environment/items/objects/well.c", "north");
    addDecorator("village garden");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/18x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x4.c");
}
