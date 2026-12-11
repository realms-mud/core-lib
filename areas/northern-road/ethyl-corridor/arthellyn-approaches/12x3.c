//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "north");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "east");
    addDecorator("village north-south road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/12x4.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/12x2.c");
}
