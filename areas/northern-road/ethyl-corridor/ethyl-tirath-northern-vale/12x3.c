//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/trees/ash-stand.c", "north");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/12x4.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/13x3.c");
}
