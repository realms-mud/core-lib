//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/ridge.c", "west");
    addItem("/lib/environment/items/objects/paired-climbing-ropes.c", "south");
    addDecorator("hill trail north-east bend");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/12x3.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/13x4.c");
}
