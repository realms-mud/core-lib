//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/trees/willow-stand.c", "west");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/10x4.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/9x3.c");
}
