//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/trees/beech-stand.c", "west");
    addDecorator("village road corner SE");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x3.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x4.c");
}
