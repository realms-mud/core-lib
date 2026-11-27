//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addDecorator("1x1 building type 3");
    addItem("/areas/eledhel/southern-city/items/roof-slate.c", "west");

    addExit("down", "/areas/eledhel/southern-city/18x2.c");
    addExit("east",
        "/areas/eledhel/southern-city/lantern-row-roofs/1x0.c");
    addExit("north",
        "/areas/eledhel/southern-city/lantern-row-roofs/0x1.c");
}
