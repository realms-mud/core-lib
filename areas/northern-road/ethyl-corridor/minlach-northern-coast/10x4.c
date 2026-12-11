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
    addFeature("/lib/environment/features/landforms/hill.c", "north");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/11x4.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/9x4.c");
}
