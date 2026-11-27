//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("village road corner SE");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/water/rocky-ocean-shore.c");
    addItem("/lib/environment/items/objects/flagpole.c", "north");
    addExit("east", "/areas/arthellyn/grounds/19x3.c");
    addExit("south", "/areas/arthellyn/grounds/18x4.c");
}
