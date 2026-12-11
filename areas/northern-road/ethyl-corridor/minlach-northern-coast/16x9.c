//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail north-west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/trees/pine-stand.c", "southeast");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/15x9.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/16x8.c");
}
