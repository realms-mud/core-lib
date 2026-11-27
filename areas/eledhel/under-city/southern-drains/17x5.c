//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("An empty stone cellar beneath the quay");
    addDecorator("ruined interior south-east corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "drain-dry-shelf.c", "north");

    addExit("south", "/areas/eledhel/under-city/southern-drains/17x6.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/18x5.c");
}
