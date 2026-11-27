//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A track follows the market-garden boundary");
    addDecorator("farm path south-east bend");
    addObject("/areas/eledhel/southern-rural/characters/old-pell.c");

    addExit("south", "/areas/eledhel/southern-rural/0x5.c");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addExit("east", "/areas/eledhel/southern-rural/1x6.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
}

