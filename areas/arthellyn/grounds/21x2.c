//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("village road T-east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addItem("/lib/environment/items/objects/rope-bundle.c", "east");
    addExit("north", "/areas/arthellyn/grounds/21x1.c");
    addExit("south", "/areas/arthellyn/lift-interior/0x2.c");
    addExit("east", "/areas/arthellyn/grounds/22x2.c");
}
