//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/hill.c", "west");
    addItem("/lib/environment/items/objects/sighting-tube.c", "south");
    addDecorator("forest trail T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/12x4.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/13x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/11x3.c");
}
