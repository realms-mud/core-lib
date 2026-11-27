//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addDecorator("hill trail north-east bend");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/12x3.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/13x4.c");
}
