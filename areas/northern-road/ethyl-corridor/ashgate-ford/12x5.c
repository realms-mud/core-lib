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
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/ashgate-ford/12x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ashgate-ford/13x5.c");
}
