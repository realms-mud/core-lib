//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/trees/alder-stand.c", "north");
    addDecorator("forest trail south-east");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x0.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/13x9.c");
}
