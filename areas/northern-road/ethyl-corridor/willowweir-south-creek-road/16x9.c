//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/15x9.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/16x8.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x9.c");
}
