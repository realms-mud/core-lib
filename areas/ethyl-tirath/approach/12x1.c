//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "center");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "east");
    addDecorator("village north-south road");
    addExit("north", "/areas/ethyl-tirath/approach/12x0.c");
    addExit("south", "/areas/ethyl-tirath/approach/12x2.c");
}
