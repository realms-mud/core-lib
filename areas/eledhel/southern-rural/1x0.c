//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A low field road runs beside a drainage cut");
    addDecorator("farm track east-west");

    addExit("east", "/areas/eledhel/southern-rural/2x0.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addExit("west", "/areas/eledhel/southern-rural/0x0.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
}

