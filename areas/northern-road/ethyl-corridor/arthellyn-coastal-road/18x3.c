//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/landforms/promontory.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addObject(
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/characters/"
        "maerin-dal.c");
    addDecorator("village tree");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x4.c");
    setEncounterLevel(2);
    addRandomCreature(({ "white-tail deer" }));
}
