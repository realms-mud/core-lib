//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("forest trail east-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/14x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/16x9.c");
}
