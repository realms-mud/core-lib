//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village garden");
    addItem("/lib/environment/items/furniture/herb-drying-rack.c", "east");
    addExit("north", "/areas/arthellyn/grounds/5x6.c");
}
