//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The old Gate Bell hangs over the weigh desk");
    addDecorator("farm path west dead end");
    addObject("/areas/eledhel/southern-rural/characters/hesk-abernay.c");
    addItem("/lib/environment/items/objects/merchant-scales.c", "east");

    addExit("west", "/areas/eledhel/southern-rural/1x0.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
}

