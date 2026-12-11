//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/landforms/hillock.c", "north");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/17x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/19x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/18x4.c");
}
