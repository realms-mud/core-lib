//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The Oeldhen kitchen garden");
    addDecorator("farm path north-east bend");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/plants/common-kitchen-garden.c",
        "west");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addExit("south", "/areas/eledhel/estates/oeldhen/grounds/1x2.c");
    addExit("east", "/areas/eledhel/estates/oeldhen/grounds/2x1.c");
    addExit("north", "/areas/eledhel/estates/oeldhen/grounds/1x0.c");
}
