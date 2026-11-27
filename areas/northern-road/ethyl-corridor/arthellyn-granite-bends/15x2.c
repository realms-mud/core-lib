//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/landforms/tor.c", "south");
    addDecorator("village road corner NE");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x3.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/16x2.c");
}
