//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c");
    addItem("/lib/environment/items/marine/fishing-net.c", "north");
    addDecorator("coast trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/8x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/6x3.c");
}
