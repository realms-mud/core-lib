//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A windbreak of beeches marks the garden boundary");
    addDecorator("farm path south-west bend");

    addExit("south", "/areas/eledhel/southern-rural/4x6.c");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addExit("west", "/areas/eledhel/southern-rural/3x7.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
}

