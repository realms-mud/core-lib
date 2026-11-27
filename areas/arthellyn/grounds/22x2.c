//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("coast trail T-west");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addExit("north", "/areas/arthellyn/grounds/22x1.c");
    addExit("south", "/areas/arthellyn/grounds/22x3.c");
    addExit("west", "/areas/arthellyn/grounds/21x2.c");
}
