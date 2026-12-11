//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/bluff.c", "south");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x9.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/8x8.c");
}
