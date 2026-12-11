//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/vegetation/charcoal-clamp.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "west");
    addDecorator("forest trail south-west");
    setEncounterLevel(2);
    addRandomCreature(({ "white-tail deer", "red fox" }));
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/9x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/8x3.c");
}
