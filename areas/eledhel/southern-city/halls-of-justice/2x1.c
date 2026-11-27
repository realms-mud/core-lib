//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/hallway.c");
    addDecorator("keep interior floor");
    addItem(
        "/areas/eledhel/southern-city/halls-of-justice/items/"
        "petition-board.c", "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");

    addExit("south", "/areas/eledhel/southern-city/halls-of-justice/2x0.c");
    addExit("north", "/areas/eledhel/southern-city/halls-of-justice/2x2.c");
    addExit("east", "/areas/eledhel/southern-city/halls-of-justice/3x1.c");
}
