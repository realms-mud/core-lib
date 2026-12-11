//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "east");
    addDecorator("forest trail north-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/10x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/10x1.c");
}
