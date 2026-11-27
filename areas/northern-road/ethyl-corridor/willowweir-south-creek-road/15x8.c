//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "none");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/16x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x8.c");
}
