//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail south-west");
    addFeature("/lib/environment/features/landforms/bluff.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/trees/fir-stand.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "west");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/9x4.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/8x3.c");
}
