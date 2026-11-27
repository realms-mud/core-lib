//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The laundry lane bends between white hedges");
    addDecorator("farm path north-east bend");
    addObject("/areas/eledhel/southern-rural/characters/mother-abbet.c");

    addExit("north", "/areas/eledhel/southern-rural/0x4.c");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addExit("east", "/areas/eledhel/southern-rural/1x3.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
}

