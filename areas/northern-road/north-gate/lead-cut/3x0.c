//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/north-gate/lead-cut/investigation-room.c";

protected void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("A crate of stripped roof lead and copper flashing "
        "is wedged into the dry culvert.");
    addFeature("/lib/environment/features/floors/stone-floor.c");
    addItem("/lib/environment/items/objects/packing-crate.c", "west");
    addItem("/lib/environment/items/objects/sack-pile.c", "east");
    addLeadCutClue("roof-lead cache", "inspectLeadCache",
        "The lead bears cut marks from city roof sheets, not a smelter. "
        "A scrap of packing paper carries the tally of a fence's stock.");
    addDecorator("ruined interior floor");

    addExit("west", "/areas/northern-road/north-gate/lead-cut/2x0.c");
    addExit("south", "/areas/northern-road/north-gate/lead-cut/3x1.c");
}
