//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/workshop.c");
    setShortDescription("The mill's hopper and grinding floor");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/crafts/mill-hopper.c", "north");
    addItem("/lib/environment/items/crafts/millstone.c", "east");
    addExit("west", "/areas/eledhel/hadrath/millward/0x0.c");
    addExit("south", "/areas/eledhel/hadrath/millward/1x1.c");
}
