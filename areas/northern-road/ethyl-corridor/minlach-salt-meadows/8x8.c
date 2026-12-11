//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The inland path reaches a low stone cairn");
    addFeature("/lib/environment/features/paths/path.c");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/9x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/7x8.c");
}
