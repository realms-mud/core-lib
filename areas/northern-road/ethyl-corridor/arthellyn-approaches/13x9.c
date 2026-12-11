//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/plants/rye-field.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/12x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/14x9.c");
}
