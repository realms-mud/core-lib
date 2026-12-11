//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/well-travelled-path.c",
        "east");
    addFeature("/lib/environment/features/landforms/hummock.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x9.c");
}
