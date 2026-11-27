//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/landforms/ridge.c", "west");
    addDecorator("village north-south road");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x0.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x2.c");
}
