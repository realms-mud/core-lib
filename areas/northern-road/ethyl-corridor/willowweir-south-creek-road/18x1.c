//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/vegetation/ash-coppice.c",
        "north");
    addItem("/lib/environment/items/objects/rope-bundle.c", "west");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x1.c");
}
