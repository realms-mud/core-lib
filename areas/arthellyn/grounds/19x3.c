//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("village road corner SW");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/water/rocky-ocean-shore.c");
    addItem("/lib/environment/items/marine/buoy.c", "north");
    addExit("south", "/areas/arthellyn/grounds/19x4.c");
    addExit("west", "/areas/arthellyn/grounds/18x3.c");
}
