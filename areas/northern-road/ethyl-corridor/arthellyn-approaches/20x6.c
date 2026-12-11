//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");
    addItem("/lib/environment/items/objects/water-trough.c", "east");
    addDecorator("village road corner NW");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/20x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/19x6.c");
}
