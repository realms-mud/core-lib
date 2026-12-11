//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "south");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/17x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x4.c");
}
