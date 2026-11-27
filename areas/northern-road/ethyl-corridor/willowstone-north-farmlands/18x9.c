//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "none");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addDecorator("village east-west road");
    addObject("/areas/northern-road/hrondil-approaches/characters/patrol.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/19x9.c");
}
