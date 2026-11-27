//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village road T-south");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/water-trough.c", "center");
    addExit("east", "/areas/arthellyn/grounds/5x5.c");
    addExit("south", "/areas/arthellyn/grounds/4x6.c");
    addExit("west", "/areas/arthellyn/grounds/3x5.c");
}
