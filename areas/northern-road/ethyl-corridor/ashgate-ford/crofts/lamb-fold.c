//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "east");
    addDecorator("village north-south road");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/common-yard.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/spring-house.c");
}
