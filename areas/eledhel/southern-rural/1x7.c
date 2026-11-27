//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A field lane passes a tin-cup well");
    addDecorator("farm track east-west");
    addObject("/areas/eledhel/southern-rural/characters/tam-feather.c");

    addExit("west", "/areas/eledhel/southern-rural/0x7.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addExit("east", "/areas/eledhel/southern-rural/2x7.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
}

