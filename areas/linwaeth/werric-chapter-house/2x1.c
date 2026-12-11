//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The chapter's armory");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/rack.c", "east");
    addItem("/areas/linwaeth/items/ironwood-blanks.c", "north");
    addExit("north", "/areas/linwaeth/werric-chapter-house/2x0.c");
    addExit("west", "/areas/linwaeth/werric-chapter-house/1x1.c");
    addExit("east", "/areas/linwaeth/werric-chapter-house/3x1.c");
}
