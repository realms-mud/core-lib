//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A field shed guards the estate's seed supply");
    addDecorator("farm track T-north");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addExit("west", "/areas/eledhel/estates/oeldhen/grounds/2x2.c");
    addExit("east", "/areas/eledhel/estates/oeldhen/grounds/4x2.c");
    addExit("north", "/areas/eledhel/estates/oeldhen/ice-house/0x0.c");
}
