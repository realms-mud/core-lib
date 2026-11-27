//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "west");
    addDecorator("forest trail T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/12x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/13x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/11x5.c");
}
