//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addItem("/lib/environment/items/lighting/camp-fire.c", "south");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addDecorator("village road corner NE");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x8.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/16x9.c");
}
