//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/long-table.c", "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");

    addExit("south", "/areas/eledhel/southern-city/halls-of-justice/2x2.c");
    addExit("west", "/areas/eledhel/southern-city/halls-of-justice/1x3.c");
    addExit("east", "/areas/eledhel/southern-city/halls-of-justice/3x3.c");
}
