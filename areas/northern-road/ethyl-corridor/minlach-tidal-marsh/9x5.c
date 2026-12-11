//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addItem("/lib/environment/items/marine/fishing-net.c", "north");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/10x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/9x4.c");
}
