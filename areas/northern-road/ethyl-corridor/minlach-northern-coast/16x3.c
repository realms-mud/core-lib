//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail north-west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "northeast");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/15x3.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/16x2.c");
}
