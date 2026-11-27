//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/crafts/seed-bin.c", "north");
    addDecorator("village east-west road");
    addObject("/areas/northern-road/hrondil-approaches/characters/crofter.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/6x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/4x2.c");
}
