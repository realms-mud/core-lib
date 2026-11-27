//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village cottage");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addExit("east", "/areas/arthellyn/grounds/4x6.c");
    addExit("north", "/areas/arthellyn/grounds/3x5.c");
}
