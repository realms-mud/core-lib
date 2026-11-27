//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/trail.c", "none");
    addItem("/lib/environment/items/objects/broken-cart.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/15x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x2.c");
}
