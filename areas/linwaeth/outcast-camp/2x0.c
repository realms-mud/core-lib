//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The children's den beneath patched canvas");
    addDecorator("village cottage");
    addItem("/lib/environment/items/objects/packing-crate.c", "north");
    addObject("/areas/linwaeth/characters/fitch.c");
    addExit("west", "/areas/linwaeth/outcast-camp/1x0.c");
}
