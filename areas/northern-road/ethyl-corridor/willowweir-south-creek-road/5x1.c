//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/path.c", "none");
    addFeature("/lib/environment/features/plants/common-kitchen-garden.c",
        "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/4x1.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/6x1.c");
}
