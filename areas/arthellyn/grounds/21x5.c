//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/pier.c");
    addDecorator("village road corner SW");
    addItem("/lib/environment/items/marine/harbor-lantern.c", "east");
    addExit("south", "/areas/arthellyn/grounds/21x6.c");
    addExit("west", "/areas/arthellyn/grounds/20x5.c");
}
