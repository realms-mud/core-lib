//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "west");
    addDecorator("village road corner NE");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/first-marker.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/bench-stone.c");
}
