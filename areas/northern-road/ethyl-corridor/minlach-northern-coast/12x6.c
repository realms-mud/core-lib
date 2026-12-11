//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail north-east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/trees/fir-stand.c", "south");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/13x6.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/12x5.c");
}
