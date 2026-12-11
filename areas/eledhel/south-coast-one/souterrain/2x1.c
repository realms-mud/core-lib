//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("A narrow break opens behind the cheese shelves");
    addItem(
        "/areas/eledhel/south-coast-one/souterrain/items/"
        "shelf-passage.c");
    addExit("north", "/areas/eledhel/south-coast-one/souterrain/2x0.c");
    addExit("west", "/areas/eledhel/south-coast-one/souterrain/1x1.c");
}
