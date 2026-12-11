//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("A cold hearth marks the older passage");
    addItem(
        "/areas/eledhel/south-coast-one/souterrain/items/cold-hearth.c");
    addItem(
        "/areas/eledhel/south-coast-one/souterrain/items/badger.c");
    addExit("east", "/areas/eledhel/south-coast-one/souterrain/2x1.c");
    addExit("west", "/areas/eledhel/south-coast-one/souterrain/0x1.c");
}
