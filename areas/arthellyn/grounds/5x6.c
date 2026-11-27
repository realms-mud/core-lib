//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village road T-east");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/marine/coiled-rope.c", "west");
    addExit("east", "/areas/arthellyn/grounds/6x6.c");
    addExit("north", "/areas/arthellyn/grounds/5x5.c");
    addExit("south", "/areas/arthellyn/grounds/5x7.c");
}
