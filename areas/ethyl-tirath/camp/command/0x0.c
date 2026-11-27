//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addItem("/lib/environment/items/lighting/lantern.c", "east");
    addItem("/lib/environment/items/furniture/trestle-table.c", "center");
    addItem("/lib/environment/items/objects/kingdom-relief-map.c", "north");
    addItem("/lib/environment/items/furniture/bench.c", "west");
    addExit("south", "/areas/ethyl-tirath/camp/5x5.c");
}
