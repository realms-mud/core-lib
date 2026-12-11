//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setEncounterLevel(2);
    addNonCombatCreature(({ "chipmunk", "white-tail deer" }));
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/trees/oak-stand.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "south");
    addDecorator("village east-west road");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir/markers/parcel-stone.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/willowweir/markers/old-milepost.c");
}
