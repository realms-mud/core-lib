//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior south-east entry alcove");
    addItem("/lib/environment/items/lighting/hearth.c", "north");
    addItem("/lib/environment/items/furniture/long-table.c", "south");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");
    addObject("/areas/arthellyn/characters/house-steward.c");
    addExit("east", "/areas/arthellyn/keep-interior/1x1.c");
    addExit("south", "/areas/arthellyn/grounds/12x1.c");
}
