//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-temple.c");
    addDecorator("temple interior floor");
    addItem("/areas/eledhel/southern-city/church-of-ilyrth/items/"
        "naming-wall.c", "north");

    addExit("west", "/areas/eledhel/southern-city/church-of-ilyrth/0x2.c");
    addExit("south", "/areas/eledhel/southern-city/church-of-ilyrth/1x3.c");
}
