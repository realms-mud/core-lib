//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/precipice.c", "east");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "south");
    addDecorator("village tree");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x1.c");
}
