//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addFeature("/lib/environment/features/landforms/hollow.c", "south");
    addDecorator("forest trail west");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/17x0.c");
}
