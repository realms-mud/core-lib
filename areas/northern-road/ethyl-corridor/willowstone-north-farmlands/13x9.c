//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x9.c");
}
