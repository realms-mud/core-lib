//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "west");
    addDecorator("village cottage");
    addObject(
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/yard-keeper.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/copse-gate.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/drying-green.c");
}
