//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("farm path south-east bend");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/water/rocky-ocean-shore.c", "west");
    addItem("/lib/environment/items/objects/milestone.c", "northwest");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/12x0.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/13x9.c");
}
