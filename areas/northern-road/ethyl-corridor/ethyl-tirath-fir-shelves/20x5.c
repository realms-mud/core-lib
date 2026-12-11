//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/glen.c", "east");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addNonCombatCreature(({ "otter" }));
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/19x5.c");
}
