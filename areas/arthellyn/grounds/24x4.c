//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("village keep gate");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/12x9.c");
    addExit("west", "/areas/arthellyn/grounds/23x4.c");
}
