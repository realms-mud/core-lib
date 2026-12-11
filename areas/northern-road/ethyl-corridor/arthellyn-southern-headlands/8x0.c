//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("farm path south dead end");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x1.c");
}
