//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("coast trail east-west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/crag.c", "south");
    addItem("/lib/environment/items/marine/shuttered-signal-lantern.c",
        "northeast");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/16x2.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/18x2.c");
}
