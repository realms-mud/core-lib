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
    addItem("/lib/environment/items/objects/hand-cart.c", "north");
    addItem("/lib/environment/items/objects/packing-crate.c", "south");
    addDecorator("east-west road");
    addExit("west", "/areas/ethyl-tirath/city/15x5.c");
    addExit("east", "/areas/ethyl-tirath/city/17x5.c");
}
