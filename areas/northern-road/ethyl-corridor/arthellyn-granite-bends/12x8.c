//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addDecorator("village road T-south");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/12x9.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/11x8.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/13x8.c");
}
