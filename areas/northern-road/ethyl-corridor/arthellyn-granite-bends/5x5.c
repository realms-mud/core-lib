//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addItem("/lib/environment/items/objects/broken-cart.c", "south");
    addDecorator("village road corner NE");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/6x5.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/5x4.c");
}
