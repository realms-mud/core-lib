//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/courtyard.c");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/objects/well.c", "east");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");

    addExit("west", "/areas/eledhel/southern-city/halls-of-justice/2x2.c");
    addExit("south", "/areas/eledhel/southern-city/halls-of-justice/3x1.c");
    addExit("north", "/areas/eledhel/southern-city/halls-of-justice/3x3.c");
}
