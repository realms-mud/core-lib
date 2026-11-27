//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addDecorator("village road corner SW");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/6x1.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/7x2.c");
}
