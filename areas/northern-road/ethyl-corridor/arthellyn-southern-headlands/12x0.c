//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("hill trail north-east bend");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/trees/rowan-stand.c", "south");
    addItem("/lib/environment/items/objects/milestone.c", "northwest");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x0.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x9.c");
}
