//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addItem("/lib/environment/items/lighting/oil-lamp.c", "west");
    addItem("/lib/environment/items/lighting/window.c", "east");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addDecorator("village cottage");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/covered-table.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/east-lane.c");
}
