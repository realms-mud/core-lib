//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("coast trail north-west corner");
    addItem("/lib/environment/items/objects/water-trough.c", "east");
    addExit("north", "/areas/arthellyn/grounds/18x1.c");
    addExit("west", "/areas/arthellyn/grounds/17x2.c");
}
