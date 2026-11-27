//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/pier.c");
    addDecorator("coast trail T-north");
    addItem("/lib/environment/items/marine/shuttered-signal-lantern.c",
        "north");
    addExit("east", "/areas/arthellyn/grounds/22x6.c");
    addExit("north", "/areas/arthellyn/grounds/21x5.c");
    addExit("west", "/areas/arthellyn/grounds/20x6.c");
}
