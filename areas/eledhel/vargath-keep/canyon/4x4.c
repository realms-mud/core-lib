//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail north-west");
    setShortDescription("A second watch tower watches the eastern shelf");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/military/archery-target.c", "east");
    addExit("north", "/areas/eledhel/vargath-keep/canyon/4x3.c");
    addExit("west", "/areas/eledhel/vargath-keep/canyon/3x4.c");
}
