//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "south");
    addFeature("/lib/environment/features/landforms/precipice.c", "east");
    addDecorator("forest trail west");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/17x8.c");
}
