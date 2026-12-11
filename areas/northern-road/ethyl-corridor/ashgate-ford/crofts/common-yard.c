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
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addDecorator("village road corner NE");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/ash-gate.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/lamb-fold.c");
}
