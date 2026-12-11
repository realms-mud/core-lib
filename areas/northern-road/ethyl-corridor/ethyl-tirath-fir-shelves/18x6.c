//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/water/stream.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addItem("/lib/environment/items/objects/stone-pile.c", "east");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/17x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/19x6.c");
}
