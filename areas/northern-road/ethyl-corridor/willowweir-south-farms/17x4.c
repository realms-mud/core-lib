//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addDecorator("village road T-south");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/18x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/16x4.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/17x5.c");
}
