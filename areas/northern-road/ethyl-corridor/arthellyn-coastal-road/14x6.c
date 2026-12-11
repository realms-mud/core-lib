//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/well-travelled-path.c",
        "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x6.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x6.c");
}
