//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail south-east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/landforms/knoll.c", "south");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/12x6.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/13x5.c");
}
