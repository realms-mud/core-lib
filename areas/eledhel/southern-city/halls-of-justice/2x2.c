//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/book-shelf.c", "west");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "north");

    addExit("south", "/areas/eledhel/southern-city/halls-of-justice/2x1.c");
    addExit("north", "/areas/eledhel/southern-city/halls-of-justice/2x3.c");
    addExit("east", "/areas/eledhel/southern-city/halls-of-justice/3x2.c");
}
