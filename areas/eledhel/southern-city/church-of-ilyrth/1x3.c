//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-temple.c");
    addDecorator("temple interior floor");
    addObject("/areas/eledhel/southern-city/characters/sister-caelwen.c");
    addItem("/lib/environment/items/lighting/window.c", "east");

    addExit("west", "/areas/eledhel/southern-city/church-of-ilyrth/0x3.c");
    addExit("north", "/areas/eledhel/southern-city/church-of-ilyrth/1x2.c");
    addExit("down", "/areas/eledhel/under-city/southern-cistern/0x2.c");
}
