//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("Bracken Hanger begins beyond the King's Road");
    addDecorator("farm track T-east");

    addExit("east", "/areas/eledhel/southwest-rural-one/16x0.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addExit("north", "/areas/eledhel/southern-rural/2x6.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("south", "/areas/eledhel/southern-rural/2x6.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
}
