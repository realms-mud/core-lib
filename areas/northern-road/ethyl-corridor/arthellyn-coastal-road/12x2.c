//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/landforms/crag.c", "east");
    addItem("/lib/environment/items/objects/outlaw-warning-sign.c", "west");
    addDecorator("village road T-west");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/11x2.c");
}
