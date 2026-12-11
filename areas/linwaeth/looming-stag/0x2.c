//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/inn.c");
    setShortDescription("Doran's brew cellar beneath the common room");
    addDecorator("keep interior floor");
    addObject("/areas/linwaeth/characters/doran.c");
    addItem("/lib/environment/items/crafts/wine-cask.c", "west");
    addExit("north", "/areas/linwaeth/looming-stag/0x1.c");
    addExit("east", "/areas/linwaeth/looming-stag/1x2.c");
}
