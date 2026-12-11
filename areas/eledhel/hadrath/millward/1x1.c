//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/workshop.c");
    setShortDescription("A low loft where grain dries above the mill");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/crafts/grain-bin.c", "north");
    addExit("north", "/areas/eledhel/hadrath/millward/1x0.c");
    addExit("west", "/areas/eledhel/hadrath/millward/0x1.c");
}
