//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/water/brook.c", "west");
    addItem("/lib/environment/items/objects/feeding-trough.c", "east");
    addObject("/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "characters/ferrin-ash.c");
    addDecorator("village garden");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/6x8.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/5x9.c");
}
