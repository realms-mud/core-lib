//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("coast trail east-west");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/cliff.c", "south");
    addItem("/lib/environment/items/marine/tide-marker.c", "northwest");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/12x1.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/10x1.c");
}
