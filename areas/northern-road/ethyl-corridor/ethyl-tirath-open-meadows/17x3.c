//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x3.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/18x3.c");
}
