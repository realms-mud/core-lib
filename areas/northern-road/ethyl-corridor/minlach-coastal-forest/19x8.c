//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/vegetation/marked-timber.c",
        "west");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addDecorator("forest trail north-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/18x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/19x7.c");
}
