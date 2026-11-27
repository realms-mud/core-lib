//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("Milestone I stands by the King's Road");
    addDecorator("farm path north-east bend");

    addExit("north", "/areas/eledhel/southern-rural/1x6.c");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addExit("east", "/areas/eledhel/southern-rural/2x5.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
}

