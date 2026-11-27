//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c",
        "center");
    addItem("/lib/environment/items/furniture/bench.c", "east");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");
    addDecorator("north-south road");
    addExit("south", "/areas/ethyl-tirath/city/12x4.c");
    addExit("north", "/areas/ethyl-tirath/city/12x2.c");
}
