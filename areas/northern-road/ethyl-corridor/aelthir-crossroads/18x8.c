//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/trees/ash-stand.c", "east");
    addItem("/lib/environment/items/objects/notice-board.c", "south");
    addDecorator("village garden");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/18x7.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/19x8.c");
}
