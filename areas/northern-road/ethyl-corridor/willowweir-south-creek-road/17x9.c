//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addItem("/lib/environment/items/objects/hitching-post.c", "north");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/16x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x9.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x8.c");
}
