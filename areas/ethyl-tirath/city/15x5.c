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
    addFeature("/lib/environment/features/water/ocean.c", "east");
    addItem("/lib/environment/items/objects/merchant-scales.c", "west");
    addDecorator("east-west road");
    addExit("west", "/areas/ethyl-tirath/city/14x5.c");
    addExit("east", "/areas/ethyl-tirath/city/16x5.c");
}
