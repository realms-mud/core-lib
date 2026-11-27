//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "none");
    addItem("/lib/environment/items/objects/outlaw-warning-sign.c", "east");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x2.c");
}
