//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The dry vault preserves the inlet stonework; "
        "a warning marks the flooded crawl east.");
    addFeature("/lib/environment/features/floors/stone-floor.c");
    addFeature("/lib/environment/features/caves/timber-supports.c",
        "south");
    setEncounterLevel(2);
    addRandomCreature(({ "rat" }));
    addDecorator("ruined interior floor");

    addExit("north", "/areas/northern-road/north-gate/lead-cut/3x0.c");
    addExit("west", "/areas/northern-road/north-gate/lead-cut/2x1.c");
}
