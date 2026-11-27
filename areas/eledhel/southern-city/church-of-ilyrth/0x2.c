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
        "cracked-sea-bell.c", "north");

    addExit("south", "/areas/eledhel/southern-city/church-of-ilyrth/0x3.c");
    addExit("east", "/areas/eledhel/southern-city/church-of-ilyrth/1x2.c");
}
