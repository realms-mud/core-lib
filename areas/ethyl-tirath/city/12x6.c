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
    addItem("/lib/environment/items/objects/hand-cart.c", "east");
    addItem("/lib/environment/items/objects/lamp-post.c", "west");
    addDecorator("north-south road");
    addExit("south", "/areas/ethyl-tirath/city/12x7.c");
    addExit("north", "/areas/ethyl-tirath/city/12x5.c");
}
