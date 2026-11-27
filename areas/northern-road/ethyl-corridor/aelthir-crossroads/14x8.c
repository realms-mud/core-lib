//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/hand-cart.c", "north");
    addItem("/lib/environment/items/objects/iron-cotter-pin.c", "west");
    addItem("/lib/environment/items/military/supply-crate.c", "south");
    addDecorator("village east-west road");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/13x8.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x8.c");
}
