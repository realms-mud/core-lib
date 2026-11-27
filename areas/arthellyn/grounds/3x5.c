//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village road corner SE");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/furniture/bench.c", "west");
    addExit("east", "/areas/arthellyn/grounds/4x5.c");
    addExit("south", "/areas/arthellyn/grounds/3x6.c");
}
