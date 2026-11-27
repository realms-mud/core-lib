//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "none");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x9.c");
}
