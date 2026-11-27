//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/study.c");
    addDecorator("keep interior north alcove");
    addItem("/lib/environment/items/furniture/table.c", "center");
    addItem("/lib/environment/items/lighting/oil-lamp.c", "west");
    addItem("/lib/environment/items/furniture/chair.c", "south");
    addExit("north", "/areas/arthellyn/keep-interior/1x1.c");
}
