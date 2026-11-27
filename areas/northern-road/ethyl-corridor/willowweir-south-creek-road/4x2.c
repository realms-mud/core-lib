//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addItem("/lib/environment/items/objects/hand-cart.c", "south");
    addDecorator("village road T-east");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/5x2.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/4x1.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/4x3.c");
}
