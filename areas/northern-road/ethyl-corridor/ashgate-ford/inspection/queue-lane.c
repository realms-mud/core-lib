//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/ashgate-ford/16x2.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/outer-rail.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/shelter.c");
}
