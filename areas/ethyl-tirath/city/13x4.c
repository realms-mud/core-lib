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
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");
    addDecorator("east-west road");
    addExit("west", "/areas/ethyl-tirath/city/12x4.c");
    addExit("east", "/areas/ethyl-tirath/city/14x4.c");
}
