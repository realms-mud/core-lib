//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The First Division's produce yard");
    addDecorator("farm track T-north");
    addObject("/areas/eledhel/southern-rural/characters/ilse-morrow.c");
    addItem("/lib/environment/items/objects/notice-board.c", "north");

    addExit("west", "/areas/eledhel/southern-rural/2x6.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addExit("north", "/areas/eledhel/southern-rural/3x7.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("east", "/areas/eledhel/southern-rural/4x6.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
}

