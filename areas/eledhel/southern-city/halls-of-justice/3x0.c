//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/bedroom.c");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/bed.c", "north");
    addItem("/lib/environment/items/furniture/chest.c", "east");

    addExit("north", "/areas/eledhel/southern-city/halls-of-justice/3x1.c");
}
