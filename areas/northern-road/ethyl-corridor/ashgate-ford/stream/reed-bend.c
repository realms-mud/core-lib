//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/stream.c", "south");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "east");
    addDecorator("village road corner SW");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/sluice-wall.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/willow-bank.c");
}
