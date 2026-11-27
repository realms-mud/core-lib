//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail east-west");
    setShortDescription("A timber watch tower overlooks the canyon road");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/military/archery-target.c", "north");
    addExit("west", "/areas/eledhel/vargath-keep/canyon/2x4.c");
    addExit("east", "/areas/eledhel/vargath-keep/canyon/4x4.c");
}
