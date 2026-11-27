//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/trees/maple-stand.c", "east");
    addDecorator("village road corner SW");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/17x6.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/18x7.c");
}
