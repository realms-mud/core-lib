//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/signPost.c", "east");
    addDecorator("village road T-north");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/12x2.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/11x3.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/13x3.c");
}
