//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/water/spring.c", "east");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x9.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x8.c");
}
