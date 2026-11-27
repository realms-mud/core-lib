//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "west");
    addDecorator("village road T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/9x2.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/8x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/7x2.c");
}
