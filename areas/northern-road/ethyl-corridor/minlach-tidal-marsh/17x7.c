//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addFeature("/lib/environment/features/water/silted-sluice.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/18x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/16x7.c");
}
