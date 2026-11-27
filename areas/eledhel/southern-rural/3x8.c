//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The south-gate road narrows between kitchen gardens");
    addDecorator("farm track north-south");
    addObject("/areas/eledhel/southern-rural/characters/dace-ambry.c");

    addExit("south", "/areas/eledhel/southern-rural/3x7.c");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addExit("north", "/areas/eledhel/southern-rural/3x9.c");
    addFeature("/lib/environment/features/paths/road.c", "north");
}

