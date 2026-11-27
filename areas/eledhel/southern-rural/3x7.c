//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A produce lane follows the picket's fence");
    addDecorator("farm track intersection");
    addObject("/areas/eledhel/southern-rural/characters/hobb-reddy.c");

    addExit("north", "/areas/eledhel/southern-rural/3x8.c");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addExit("west", "/areas/eledhel/southern-rural/2x7.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addExit("south", "/areas/eledhel/southern-rural/3x6.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("east", "/areas/eledhel/southern-rural/4x7.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
}

