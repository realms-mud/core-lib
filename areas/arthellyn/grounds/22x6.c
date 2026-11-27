//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/pier.c");
    addDecorator("coast trail east-west");
    addItem("/lib/environment/items/marine/dock.c", "north");
    addItem("/lib/environment/items/marine/rowboat.c", "south");
    addItem("/lib/environment/items/marine/harbor-lantern.c", "north");
    addExit("east", "/areas/arthellyn/lift-interior/0x0.c");
    addExit("west", "/areas/arthellyn/grounds/21x6.c");
    addObject("/areas/arthellyn/characters/arwaniel.c");
    addObject("/areas/arthellyn/characters/erulasse.c");
    addObject("/areas/arthellyn/characters/harbour-hand.c");
}
