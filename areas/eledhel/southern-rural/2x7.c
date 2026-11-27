//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A cart-rutted lane skirts the garden plots");
    addDecorator("farm track east-west");

    addExit("west", "/areas/eledhel/southern-rural/1x7.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addExit("east", "/areas/eledhel/southern-rural/3x7.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
}

