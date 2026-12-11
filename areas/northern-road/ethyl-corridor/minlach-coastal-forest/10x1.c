//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c");
    addItem("/lib/environment/items/objects/signPost.c", "west");
    addDecorator("forest trail T-east");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/10x0.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/10x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/11x1.c");
}
