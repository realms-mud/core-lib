//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail north-east");
    addFeature("/lib/environment/features/landforms/hillock.c", "west");
    addFeature("/lib/environment/features/trees/fir-stand.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/9x1.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/8x0.c");
}
