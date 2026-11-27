//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/water/spring.c", "west");
    addDecorator("village road corner SE");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/7x7.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/6x8.c");
}
