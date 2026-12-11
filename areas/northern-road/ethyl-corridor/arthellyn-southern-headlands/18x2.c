//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("coast trail north-west corner");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/landforms/knoll.c", "south");
    addItem("/lib/environment/items/objects/hand-cart.c", "north");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/17x2.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x1.c");
}
