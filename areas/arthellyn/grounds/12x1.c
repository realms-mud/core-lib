//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addExit("east", "/areas/arthellyn/grounds/13x1.c");
    addExit("north", "/areas/arthellyn/keep-interior/0x1.c");
    addExit("west", "/areas/arthellyn/grounds/11x1.c");
    addExit("south", "/areas/arthellyn/grounds/12x2.c");
}
