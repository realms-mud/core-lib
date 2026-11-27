//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/trees/elder-stand.c", "west");
    addDecorator("village road T-east");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x3.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/16x4.c");
}
