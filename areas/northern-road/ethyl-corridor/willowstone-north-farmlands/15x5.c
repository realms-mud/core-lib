//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/16x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x4.c");
}
