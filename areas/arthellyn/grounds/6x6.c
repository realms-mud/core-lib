//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village road corner NW");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/furniture/workbench.c", "south");
    addExit("north", "/areas/arthellyn/grounds/6x5.c");
    addExit("west", "/areas/arthellyn/grounds/5x6.c");
}
