//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/sandy-shoreline.c");
    addDecorator("village road T-east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/water/sandy-sea-beach.c");
    addExit("east", "/areas/arthellyn/grounds/21x5.c");
    addExit("north", "/areas/arthellyn/grounds/20x4.c");
    addExit("south", "/areas/arthellyn/grounds/20x6.c");
}
