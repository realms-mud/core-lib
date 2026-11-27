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
    addFeature("/lib/environment/features/floors/brick-floor.c", "west");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "north");
    addDecorator("1x1 building type 4");
    addExit("east", "/areas/ethyl-tirath/city/10x5.c");
    addExit("west", "/areas/ethyl-tirath/city/farrier/0x0.c");
}
