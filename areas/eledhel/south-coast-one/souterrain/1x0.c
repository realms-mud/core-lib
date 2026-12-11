//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("A narrow stone-lined passage runs below "
        "the holding");
    addItem(
        "/areas/eledhel/south-coast-one/souterrain/items/"
        "stone-lined-passage.c");
    addExit("west", "/areas/eledhel/south-coast-one/souterrain/0x0.c");
    addExit("east", "/areas/eledhel/south-coast-one/souterrain/2x0.c");
}
