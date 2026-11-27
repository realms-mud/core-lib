//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("coast trail T-south");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addExit("east", "/areas/arthellyn/grounds/21x4.c");
    addExit("south", "/areas/arthellyn/grounds/20x5.c");
    addExit("west", "/areas/arthellyn/grounds/19x4.c");
}
