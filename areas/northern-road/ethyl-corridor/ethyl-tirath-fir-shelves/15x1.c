//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/trees/balsam-fir-stand.c",
        "north");
    addItem("/lib/environment/items/objects/fox-tracks.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/14x1.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/16x1.c");
}
