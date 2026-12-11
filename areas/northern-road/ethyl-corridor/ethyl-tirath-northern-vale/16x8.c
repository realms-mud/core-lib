//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/16x9.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/15x8.c");
}
