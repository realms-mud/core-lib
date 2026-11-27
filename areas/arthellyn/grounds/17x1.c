//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("coast trail T-south");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addExit("east", "/areas/arthellyn/grounds/18x1.c");
    addExit("south", "/areas/arthellyn/grounds/17x2.c");
    addExit("west", "/areas/arthellyn/grounds/16x1.c");
}
