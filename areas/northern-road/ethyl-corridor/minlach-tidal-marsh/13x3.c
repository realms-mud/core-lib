//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addItem("/lib/environment/items/marine/tide-marker.c", "north");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/14x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x3.c");
}
