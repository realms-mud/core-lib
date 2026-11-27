//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c",
        "center");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addDecorator("village road T-north");
    addExit("west", "/areas/ethyl-tirath/camp/0x5.c");
    addExit("east", "/areas/ethyl-tirath/camp/2x5.c");
    addExit("north", "/areas/ethyl-tirath/camp/1x6.c");
}
