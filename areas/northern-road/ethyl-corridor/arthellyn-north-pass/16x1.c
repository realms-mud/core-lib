//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addItem("/lib/environment/items/objects/cistern-hand-pump.c", "south");
    addDecorator("forest trail north-west");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/16x0.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/15x1.c");
}
