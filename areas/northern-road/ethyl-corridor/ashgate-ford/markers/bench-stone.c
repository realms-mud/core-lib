//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addDecorator("village road corner SE");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/wall-glimpse.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/markers/survey-pole.c");
}
