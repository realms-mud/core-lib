//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setEncounterLevel(2);
    addRandomCreature(({ "bat" }));
    addFeature("/lib/environment/features/paths/path.c", "south");
    addDecorator("keep interior floor");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/12x0.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/11x1.c");
}
