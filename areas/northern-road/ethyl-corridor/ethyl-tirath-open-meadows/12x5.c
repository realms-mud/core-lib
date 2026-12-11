//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "north");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/11x5.c");
}
