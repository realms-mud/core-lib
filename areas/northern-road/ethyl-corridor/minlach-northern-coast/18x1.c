//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail south-east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/hollow.c", "north");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/18x2.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/19x1.c");
}
