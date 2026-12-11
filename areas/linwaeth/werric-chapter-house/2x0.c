//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The roll room beneath the Werric chapel");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/lectern.c", "north");
    addObject("/areas/items/books/embers-of-alliance.c");
    addExit("west", "/areas/linwaeth/werric-chapter-house/1x0.c");
    addExit("east", "/areas/linwaeth/werric-chapter-house/3x0.c");
    addExit("south", "/areas/linwaeth/werric-chapter-house/2x1.c");
}
