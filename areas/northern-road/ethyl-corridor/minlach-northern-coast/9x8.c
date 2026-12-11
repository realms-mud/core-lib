//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail north-east");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/landforms/hillock.c", "south");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/10x8.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/9x7.c");
}
