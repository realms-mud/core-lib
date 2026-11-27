//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("rocky shore");
    addItem("/lib/environment/items/objects/flagpole.c", "east");
    addExit("south", "/areas/arthellyn/grounds/4x3.c");
    addObject("/areas/arthellyn/characters/cliff-eagle.c");
}
