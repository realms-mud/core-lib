//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addDecorator("village east-west road");
    addObject(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/inspector.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/records-shed.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/outer-rail.c");
}
