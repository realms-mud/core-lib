//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/landforms/hollow.c", "south");
    addItem("/lib/environment/items/objects/packing-crate.c", "north");
    addItem("/lib/environment/items/objects/hand-cart.c", "west");
    addDecorator("forest trail west");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/17x8.c");
}
