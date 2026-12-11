//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail north-west");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/trees/ash-stand.c", "south");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/17x2.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/18x1.c");
}
