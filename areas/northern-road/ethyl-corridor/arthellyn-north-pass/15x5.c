//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/precipice.c", "south");
    addItem("/lib/environment/items/objects/paired-climbing-ropes.c", "north");
    addDecorator("hill pass east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/16x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/14x5.c");
}
