//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/water/stream.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/17x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/19x6.c");
}
