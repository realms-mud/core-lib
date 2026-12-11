//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "northwest");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ashgate-ford/12x4.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ashgate-ford/13x3.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/field-lane.c");
}
