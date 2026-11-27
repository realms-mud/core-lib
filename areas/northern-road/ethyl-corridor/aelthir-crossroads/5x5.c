//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addDecorator("village road corner NE");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/6x5.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/5x4.c");
}
