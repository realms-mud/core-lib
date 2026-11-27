//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/10x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x5.c");
}
