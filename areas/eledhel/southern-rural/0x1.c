//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A ditch-side lane where the city drains run south");
    addDecorator("farm track north-south");
    addObject("/areas/eledhel/southern-rural/characters/wilmot-gatch.c");

    addExit("south", "/areas/eledhel/southern-rural/0x0.c");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addExit("north", "/areas/eledhel/southern-rural/0x2.c");
    addFeature("/lib/environment/features/paths/road.c", "north");
}

