//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/mine.c");
    setShortDescription("Penrick sorts the iron nodules beside his drying shed");
    addDecorator("keep interior floor");
    addObject("/areas/eledhel/hadrath/characters/penrick.c");
    addItem("/lib/environment/items/crafts/ore-pile.c", "south");
    addExit("north", "/areas/eledhel/hadrath/red-ford-pits/1x0.c");
    addExit("east", "/areas/eledhel/hadrath/red-ford-pits/2x1.c");
}
