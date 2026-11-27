//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/landforms/hollow.c", "west");
    addDecorator("village north-south road");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/18x6.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/18x8.c");
}
