//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/11x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x2.c");
}
