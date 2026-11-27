//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "east");
    addDecorator("village road corner NW");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x6.c");
}
