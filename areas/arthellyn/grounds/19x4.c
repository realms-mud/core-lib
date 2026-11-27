//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("coast trail T-north");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addExit("east", "/areas/arthellyn/grounds/20x4.c");
    addExit("north", "/areas/arthellyn/grounds/19x3.c");
    addExit("west", "/areas/arthellyn/grounds/18x4.c");
}
