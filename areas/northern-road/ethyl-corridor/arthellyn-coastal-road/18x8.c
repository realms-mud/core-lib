//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x8.c");
}
