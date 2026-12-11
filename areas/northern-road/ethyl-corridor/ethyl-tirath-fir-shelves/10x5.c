//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/trees/fir-stand.c", "north");
    addItem("/lib/environment/items/objects/feeding-trough.c", "west");
    addNonCombatCreature(({ "white-tail deer" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/11x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/9x5.c");
}
