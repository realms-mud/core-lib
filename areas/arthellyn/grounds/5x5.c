//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/milestone.c", "center");
    addExit("east", "/areas/arthellyn/grounds/6x5.c");
    addExit("south", "/areas/arthellyn/grounds/5x6.c");
    addExit("west", "/areas/arthellyn/grounds/4x5.c");
    addExit("north", "/areas/arthellyn/grounds/5x4.c");
}
