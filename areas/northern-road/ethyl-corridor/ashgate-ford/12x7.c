//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "north");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ashgate-ford/12x8.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ashgate-ford/13x7.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/road-return.c");
}
