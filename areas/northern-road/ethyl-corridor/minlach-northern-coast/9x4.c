//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail north-east");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/landforms/ridge.c", "south");
    addItem("/lib/environment/items/objects/stone-pile.c", "northwest");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/10x4.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/9x3.c");
}
