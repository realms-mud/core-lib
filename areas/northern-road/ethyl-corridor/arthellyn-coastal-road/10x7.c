//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/hunter-shelter.c", "south");
    addItem("/lib/environment/items/lighting/camp-fire.c", "north");
    addDecorator("village cottage");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x7.c");
}
