//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/vegetation/marked-timber.c",
        "north");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/16x2.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/18x2.c");
}
