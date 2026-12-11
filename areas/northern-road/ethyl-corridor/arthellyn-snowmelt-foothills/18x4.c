//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addItem("/lib/environment/items/marine/shuttered-signal-lantern.c",
        "north");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addDecorator("village road T-east");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x4.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x3.c");
}
