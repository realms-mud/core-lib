//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/inn.c");
    setShortDescription("The old cellar sealed beneath the rebuilt inn");
    addDecorator("keep interior floor");
    addItem("/areas/linwaeth/items/child-knife.c", "west");
    addItem("/lib/environment/items/furniture/chest.c", "south");
    addExit("north", "/areas/linwaeth/looming-stag/2x1.c");
    addExit("west", "/areas/linwaeth/looming-stag/1x2.c");
}
