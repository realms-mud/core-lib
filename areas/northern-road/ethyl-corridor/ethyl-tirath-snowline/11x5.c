//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/water/stream.c", "north");
    addDecorator("forest trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/12x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/10x5.c");
}
