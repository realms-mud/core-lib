//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/trees/hazel-stand.c", "west");
    addItem("/lib/environment/items/objects/broken-cart.c", "east");
    addDecorator("village north-south road");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/5x5.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/5x3.c");
}
