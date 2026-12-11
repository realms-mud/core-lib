//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("A warning marks the flooded crawl: it fills if "
        "the sluice is opened.");
    addFeature("/lib/environment/features/floors/stone-floor.c");
    addFeature("/lib/environment/features/water/silted-sluice.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addDecorator("ruined interior floor");

    addExit("west", "/areas/northern-road/north-gate/lead-cut/0x0.c");
    addExit("east", "/areas/northern-road/north-gate/lead-cut/2x0.c");
    addExit("south", "/areas/northern-road/north-gate/lead-cut/2x1.c");
}
