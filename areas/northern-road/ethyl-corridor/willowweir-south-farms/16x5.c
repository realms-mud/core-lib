//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "south");
    addDecorator("village road T-south");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/15x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/17x5.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/16x4.c");
}
