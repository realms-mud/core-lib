//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "none");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x4.c");
}
