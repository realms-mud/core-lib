//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "south");
    addItem("/lib/environment/items/objects/milestone.c", "northeast");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x0.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x9.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/11x9.c");
}
