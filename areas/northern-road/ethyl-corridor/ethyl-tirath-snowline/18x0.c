//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addItem("/lib/environment/items/objects/cistern-hand-pump.c", "south");
    addItem("/lib/environment/items/objects/water-trough.c", "west");
    addDecorator("forest trail west");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/17x0.c");
}
