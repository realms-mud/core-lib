//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x9.c");
}
