//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/stream.c", "south");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/13x1.c");
}
