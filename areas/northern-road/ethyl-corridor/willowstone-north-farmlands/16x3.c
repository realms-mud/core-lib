//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/water/stream.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addDecorator("village garden");
    addNonCombatCreature(({ "white-tail deer", "red fox" }));
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x3.c");
}
