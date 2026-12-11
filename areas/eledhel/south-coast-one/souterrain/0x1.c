//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("A sealed niche is cut into the old stonework");
    addItem(
        "/areas/eledhel/south-coast-one/souterrain/items/sealed-niche.c");
    addExit("east", "/areas/eledhel/south-coast-one/souterrain/1x1.c");
}
