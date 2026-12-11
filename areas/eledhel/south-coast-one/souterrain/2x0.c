//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("Cheese shelves and a press fill the cool chamber");
    addItem("/lib/environment/items/crafts/cheese-press.c");
    addItem(
        "/areas/eledhel/south-coast-one/souterrain/items/"
        "cheese-shelves.c");
    addObject(
        "/areas/eledhel/south-coast-one/souterrain/characters/lowenna.c");
    addExit("west", "/areas/eledhel/south-coast-one/souterrain/1x0.c");
    addExit("south", "/areas/eledhel/south-coast-one/souterrain/2x1.c");
}
