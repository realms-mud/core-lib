//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("rocky shore");
    addFeature("/lib/environment/features/water/ravine-waterfall.c");
    addItem("/lib/environment/items/furniture/bench.c", "west");
    addExit("north", "/areas/arthellyn/grounds/22x2.c");
}
