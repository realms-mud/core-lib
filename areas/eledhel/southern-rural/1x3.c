//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("Linen dries on every hawthorn along this green");
    addDecorator("farm path south-west bend");
    addObject("/areas/eledhel/southern-rural/characters/sissel.c");

    addExit("south", "/areas/eledhel/southern-rural/1x2.c");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addExit("west", "/areas/eledhel/southern-rural/0x3.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
}

