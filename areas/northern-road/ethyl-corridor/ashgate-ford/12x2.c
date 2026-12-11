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
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "northwest");
    addDecorator("village road T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/ashgate-ford/13x2.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ashgate-ford/12x1.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/roadward-turn.c");
}
