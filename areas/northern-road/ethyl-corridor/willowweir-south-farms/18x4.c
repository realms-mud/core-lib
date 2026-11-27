//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/water/spring.c", "east");
    addItem("/lib/environment/items/objects/well.c", "north");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/18x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/17x4.c");
}
