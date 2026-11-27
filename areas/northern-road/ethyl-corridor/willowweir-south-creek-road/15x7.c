//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addDecorator("village road corner NW");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/15x6.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x7.c");
}
