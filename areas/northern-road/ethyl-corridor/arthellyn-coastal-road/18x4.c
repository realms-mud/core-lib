//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addItem("/lib/environment/items/marine/shuttered-signal-lantern.c",
        "east");
    addItem("/lib/environment/items/lighting/lantern.c", "west");
    addDecorator("village road T-east");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x4.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x3.c");
}
