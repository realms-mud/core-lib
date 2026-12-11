//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail east");
    addFeature("/lib/environment/features/landforms/precipice.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/water/ocean.c", "south");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/9x3.c");
}
