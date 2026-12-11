//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/workshop.c");
    setShortDescription("Hesper's oven and the bread cooling shelves");
    addDecorator("keep interior floor");
    addObject("/areas/eledhel/hadrath/characters/hesper.c");
    addItem("/lib/environment/items/crafts/bread-oven.c", "east");
    addItem("/lib/environment/items/crafts/flour-sack.c", "west");
    addExit("north", "/areas/eledhel/hadrath/millward/0x0.c");
    addExit("east", "/areas/eledhel/hadrath/millward/1x1.c");
}
