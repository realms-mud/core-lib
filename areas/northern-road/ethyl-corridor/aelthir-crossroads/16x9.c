//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addItem("/lib/environment/items/lighting/lantern.c", "east");
    addDecorator("village cottage");
    addObject("/areas/northern-road/ethyl-corridor/aelthir-crossroads/characters/"
        "ila-warden.c");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x9.c");
}
