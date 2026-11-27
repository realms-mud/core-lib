//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail east");
    setShortDescription("Ulla's carters stack iron under the crowfoot brand");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/wagon.c", "north");
    addItem("/lib/environment/items/objects/packing-crate.c", "south");
    addExit("east", "/areas/eledhel/vargath-keep/canyon/1x4.c");
}
