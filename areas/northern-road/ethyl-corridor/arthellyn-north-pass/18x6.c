//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/water/tidal-pool.c", "south");
    addFeature("/lib/environment/features/landforms/bluff.c", "north");
    addItem("/lib/environment/items/objects/water-trough.c", "west");
    addDecorator("forest trail west");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/17x6.c");
}
