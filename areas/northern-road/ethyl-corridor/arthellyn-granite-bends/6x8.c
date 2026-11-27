//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/water/spring.c", "west");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addDecorator("village north-south road");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/6x7.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/6x9.c");
}
