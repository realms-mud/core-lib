//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/tundra.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addItem("/lib/environment/items/objects/stone-pile.c", "north");
    addDecorator("hill pass east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/16x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/14x3.c");
}
