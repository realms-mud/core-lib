//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addItem("/lib/environment/items/furniture/table.c", "center");
    addItem("/lib/environment/items/furniture/cradle.c", "north");
    addItem("/lib/environment/items/lighting/hearth.c", "west");
    addDecorator("path");
    addObject("/areas/ethyl-tirath/city/characters/resident.c");
    addExit("east", "/areas/ethyl-tirath/city/14x2.c");
}
