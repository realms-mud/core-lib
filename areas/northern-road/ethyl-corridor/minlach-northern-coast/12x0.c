//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail north-east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/trees/rowan-stand.c", "south");
    addItem("/lib/environment/items/objects/milestone.c", "northwest");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/13x0.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/12x9.c");
}
