//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The cart path reaches Halidhen's west yards");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "north");
    addItem("/lib/environment/items/furniture/bench.c", "east");
    addObject("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/ebba-lark.c");
    addDecorator("farm path west dead end");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x8.c");
}
