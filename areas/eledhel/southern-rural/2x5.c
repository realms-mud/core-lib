//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A cart track climbs from the garden ditch");
    addDecorator("forest trail north-west");

    addExit("west", "/areas/eledhel/southern-rural/1x5.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addExit("north", "/areas/eledhel/southern-rural/2x6.c");
    addFeature("/lib/environment/features/paths/road.c", "north");
}

