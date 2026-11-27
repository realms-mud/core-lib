//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/feeding-trough.c", "south");
    addDecorator("village road T-east");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/4x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/5x3.c");
}
