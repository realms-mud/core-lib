//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The glasshouse warms the seed beds");
    addDecorator("farm path south dead end");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/lighting/window.c", "east");
    addExit("south", "/areas/eledhel/estates/oeldhen/grounds/1x1.c");
}
