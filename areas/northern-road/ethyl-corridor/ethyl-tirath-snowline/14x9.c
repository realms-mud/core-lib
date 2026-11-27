//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/bluff.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addDecorator("hill pass east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/15x9.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/13x9.c");
}
