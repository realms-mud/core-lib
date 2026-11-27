//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c",
        "center");
    addItem("/lib/environment/items/objects/packing-crate.c", "west");
    addItem("/lib/environment/items/objects/merchant-scales.c", "east");
    addDecorator("village road T-south");
    addObject("/areas/ethyl-tirath/camp/characters/quartermaster.c");
    addExit("west", "/areas/ethyl-tirath/camp/2x5.c");
    addExit("east", "/areas/ethyl-tirath/camp/4x5.c");
    addExit("south", "/areas/ethyl-tirath/camp/3x4.c");
}
