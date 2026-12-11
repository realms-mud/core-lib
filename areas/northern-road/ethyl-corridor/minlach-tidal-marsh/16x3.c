//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "south");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/17x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/15x3.c");
}
