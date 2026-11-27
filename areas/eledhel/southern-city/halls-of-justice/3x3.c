//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/chest.c", "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");
    addItem(
        "/areas/eledhel/southern-city/halls-of-justice/items/"
        "sealed-flood-grille.c", "north");

    addExit("south", "/areas/eledhel/southern-city/halls-of-justice/3x2.c");
    addExit("west", "/areas/eledhel/southern-city/halls-of-justice/2x3.c");
    addExit("down", "/areas/eledhel/under-city/southern-drains/12x4.c");
}
