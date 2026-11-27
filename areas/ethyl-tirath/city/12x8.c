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
    addFeature("/lib/environment/features/floors/flagstone-floor.c",
        "south");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");
    addDecorator("north-south road");
    addExit("south", "/areas/ethyl-tirath/city/12x9.c");
    addExit("north", "/areas/ethyl-tirath/city/12x7.c");
}
