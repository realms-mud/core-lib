//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "west");
    addDecorator("forest trail north-east");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/8x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/7x7.c");
}
