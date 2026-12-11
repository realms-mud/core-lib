//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("hill trail south-west bend");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/promontory.c", "west");
    addItem("/lib/environment/items/marine/shuttered-signal-lantern.c",
        "north");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addObject(
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/characters/"
        "maira-ven.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x8.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x7.c");
}
