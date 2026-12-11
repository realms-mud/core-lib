//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/inn.c");
    setShortDescription("The Inaeus family room above the kitchen");
    addDecorator("keep interior floor");
    addItem("/areas/linwaeth/items/black-beam.c", "north");
    addItem("/lib/environment/items/furniture/long-table.c", "west");
    addObject("/areas/linwaeth/characters/hesta.c");
    addObject("/areas/linwaeth/characters/cass.c");
    addExit("west", "/areas/linwaeth/looming-stag/0x0.c");
    addExit("east", "/areas/linwaeth/looming-stag/2x0.c");
    addExit("south", "/areas/linwaeth/looming-stag/1x1.c");
}
