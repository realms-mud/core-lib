//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addFeature("/lib/environment/features/water/stream.c", "south");
    addDecorator("village north-south road");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/old-weir.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/east-bank.c");
}
