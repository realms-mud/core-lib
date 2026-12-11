//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x1.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x1.c");
}
