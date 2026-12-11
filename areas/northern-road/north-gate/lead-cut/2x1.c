//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The flooded crawl is dangerous if the sluice "
        "is open; the water reaches the roof in a hard surge.");
    addFeature("/lib/environment/features/floors/stone-floor.c");
    addFeature("/lib/environment/features/water/flooded-gallery.c",
        "north");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "west");
    setEncounterLevel(3);
    addRandomCreature(({ "rat" }));
    addDecorator("ruined interior floor");

    addExit("north", "/areas/northern-road/north-gate/lead-cut/1x0.c");
    addExit("west", "/areas/northern-road/north-gate/lead-cut/1x1.c");
    addExit("east", "/areas/northern-road/north-gate/lead-cut/3x1.c");
}
