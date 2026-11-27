//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "center");
    addFeature("/lib/environment/features/trees/oak-stand.c", "east");
    addItem("/lib/environment/items/objects/signPost.c", "west");
    addDecorator("village north-south road");
    addExit("north", "/areas/ethyl-tirath/approach/12x6.c");
    addExit("south", "/areas/ethyl-tirath/approach/12x8.c");
}
