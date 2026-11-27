//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior floor");
    addItem(
        "/areas/eledhel/southern-city/halls-of-justice/items/"
        "broken-wheel.c", "west");
    addItem("/lib/environment/items/furniture/bench.c", "east");
    addObject(
        "/areas/eledhel/southern-city/halls-of-justice/characters/"
        "petitioner.c");

    addExit("north", "/areas/eledhel/southern-city/halls-of-justice/2x1.c");
    addExit("east", "/areas/eledhel/southern-city/halls-of-justice/1x0.c");
}
