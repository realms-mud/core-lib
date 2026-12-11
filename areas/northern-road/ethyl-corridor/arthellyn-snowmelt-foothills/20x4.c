//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/20x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x4.c");
}
