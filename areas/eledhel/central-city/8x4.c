//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");

    setShortDescription("The Wall Roll office stands beside the copyists' lane");
    addFeature("/lib/environment/features/paths/cobblestone-road.c",
        "south");
    addItem("/lib/environment/items/objects/notice-board.c", "west");
    addBuilding("/lib/environment/buildings/civic/archive.c", "east",
        "/areas/eledhel/central-city/wall-roll-office/0x0.c");
    addDecorator("1x1 building type 7");

    addExit("north", "/areas/eledhel/central-city/8x3.c");
    addExit("south", "/areas/eledhel/central-city/8x5.c");
}
