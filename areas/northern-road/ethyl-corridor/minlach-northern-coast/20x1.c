//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail west");
    addFeature("/lib/environment/features/landforms/bluff.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/water/ocean.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/19x1.c");
}
