//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x6.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x6.c");
}
