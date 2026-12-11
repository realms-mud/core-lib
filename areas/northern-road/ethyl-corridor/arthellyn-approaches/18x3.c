//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/landforms/hillock.c", "north");
    addItem("/lib/environment/items/furniture/bench.c", "west");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addObject(
        "/areas/northern-road/ethyl-corridor/arthellyn-approaches/characters/"
        "elen-voss.c");
    addDecorator("village tree");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/18x4.c");
}
