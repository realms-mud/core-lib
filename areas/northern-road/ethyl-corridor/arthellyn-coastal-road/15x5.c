//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/well-travelled-path.c",
        "east");
    addFeature("/lib/environment/features/trees/rowan-stand.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x5.c");
}
