//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SW");
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/water/spring.c", "west");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/9x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/8x0.c");
}
