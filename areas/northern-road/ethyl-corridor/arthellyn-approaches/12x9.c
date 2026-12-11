//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x0.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/13x9.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/11x9.c");
}
