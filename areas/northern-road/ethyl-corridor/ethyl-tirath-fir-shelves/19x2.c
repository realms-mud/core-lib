//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SE");
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/landforms/distant-peak.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "east");
    addNonCombatCreature(({ "red fox" }));
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/19x3.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/20x2.c");
}
