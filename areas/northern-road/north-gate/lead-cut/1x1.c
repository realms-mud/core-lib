//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The inlet grate admits water from the Alder Cut; "
        "a mark warns the flooded crawl east fills when the sluice opens.");
    addFeature("/lib/environment/features/floors/stone-floor.c");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addFeature("/lib/environment/features/caves/timber-supports.c",
        "north");
    addDecorator("ruined interior floor");

    addExit("east", "/areas/northern-road/north-gate/lead-cut/2x1.c");
}
