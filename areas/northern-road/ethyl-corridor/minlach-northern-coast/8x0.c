//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail south");
    addFeature("/lib/environment/features/trees/hemlock-stand.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addItem("/lib/environment/items/objects/woodpile.c", "north");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/8x1.c");
}
