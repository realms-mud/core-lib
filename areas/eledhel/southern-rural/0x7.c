//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The King's Road passes the Last Look shrine");
    addDecorator("farm track east-west");
    addObject("/areas/eledhel/southern-rural/characters/brother-caddock.c");
    addItem("/lib/environment/items/lighting/candle.c", "north");

    addExit("east", "/areas/eledhel/southern-rural/1x7.c");
    addFeature("/lib/environment/features/paths/road.c", "east");

    addExit("west", "/areas/eledhel/southwest-rural-one/24x0.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
}
