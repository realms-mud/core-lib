//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addItem("/lib/environment/items/objects/notice-board.c", "south");
    addDecorator("village road corner NE");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/18x7.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/19x8.c");
}
