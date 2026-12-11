//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/vegetation/marked-timber.c",
        "north");
    addDecorator("forest trail T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/13x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/11x5.c");
}
