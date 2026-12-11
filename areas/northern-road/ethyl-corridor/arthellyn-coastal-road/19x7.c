//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/well-travelled-path.c",
        "east");
    addFeature("/lib/environment/features/trees/hazel-stand.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x7.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x7.c");
}
