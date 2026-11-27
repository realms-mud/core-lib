//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/objects/fox-tracks.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/16x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x2.c");
}
