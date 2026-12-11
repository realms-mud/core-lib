//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/military/signal-fire.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addDecorator("village road T-east");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/18x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/19x4.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/18x3.c");
}
