//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-temple.c");
    addDecorator("temple interior sanctuary");
    addObject("/areas/eledhel/southern-city/characters/streets/sileth.c");
    addItem("/areas/eledhel/southern-city/church-of-ilyrth/items/"
        "altar-of-ilyrth.c", "south");

    addExit("north", "/areas/eledhel/southern-city/church-of-ilyrth/0x2.c");
    addExit("east", "/areas/eledhel/southern-city/church-of-ilyrth/1x3.c");
    addExitWithDoor("west", "/areas/eledhel/southern-city/12x5.c");
}
