//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The granary yard smells of dry straw");
    addDecorator("farm track T-west");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addExit("south", "/areas/eledhel/estates/oeldhen/grounds/2x2.c");
    addExit("north", "/areas/eledhel/estates/oeldhen/grounds/2x0.c");
    addExit("west", "/areas/eledhel/estates/oeldhen/grounds/1x1.c");
}
