//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The Fenwicks' plain kitchen and workroom");
    addDecorator("keep interior floor");
    addObject("/areas/eledhel/hadrath/characters/ulla.c");
    addObject("/areas/eledhel/hadrath/characters/bram.c");
    addItem("/lib/environment/items/furniture/table.c", "east");
    addItem("/lib/environment/items/lighting/hearth.c", "north");
    addExit("west", "/areas/eledhel/hadrath/stag-well/0x0.c");
}
