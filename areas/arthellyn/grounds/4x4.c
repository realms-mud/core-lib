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
    addExit("east", "/areas/arthellyn/grounds/5x4.c");
    addExit("north", "/areas/arthellyn/grounds/4x3.c");
    addExit("west", "/areas/arthellyn/grounds/3x4.c");
    addObject("/areas/arthellyn/characters/blue-cloth-guide.c");
}
