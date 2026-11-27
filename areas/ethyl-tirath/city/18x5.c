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
    addItem("/lib/environment/items/objects/rope-bundle.c", "north");
    addItem("/lib/environment/items/marine/dock.c", "center");
    addItem("/lib/environment/items/marine/pier.c", "east");
    addDecorator("dock");
    addObject("/areas/ethyl-tirath/city/characters/dock-porter.c");
    addExit("west", "/areas/ethyl-tirath/city/17x5.c");
    addExit("north", "/areas/ethyl-tirath/city/18x6.c");
    addExit("south", "/areas/ethyl-tirath/city/port-office/0x0.c");
}
