//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior south wall entry");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "south");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "drainwarden-hatch.c", "west");

    addExit("south", "/areas/eledhel/under-city/southern-drains/12x7.c");
    addExit("up", "/areas/eledhel/southern-city/12x4.c");
}
