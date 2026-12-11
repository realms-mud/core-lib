//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/water/ravine-brook.c", "north");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/14x1.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/16x1.c");
}
