//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/workshop.c");
    setShortDescription("The mill wheel room, loud with turning water");
    addDecorator("keep interior floor");
    addObject("/areas/eledhel/hadrath/characters/garrow.c");
    addItem("/lib/environment/items/crafts/mill-wheel.c", "south");
    addExit("up", "/areas/eledhel/hadrath/watchlands/9x6.c");
    addExit("east", "/areas/eledhel/hadrath/millward/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/millward/0x1.c");
}
