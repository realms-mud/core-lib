//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SE");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/water/river-with-bridge.c", "none");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/19x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/20x5.c");
}
