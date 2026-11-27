//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/20x9.c");
}
