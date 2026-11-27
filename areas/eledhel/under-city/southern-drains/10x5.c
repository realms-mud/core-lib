//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("A bend in the western runoff culvert");
    addDecorator("ruined interior south-east corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "drain-tally-wall.c", "north");

    addExit("east", "/areas/eledhel/under-city/southern-drains/11x5.c");
    addExit("south", "/areas/eledhel/under-city/southern-drains/10x6.c");
}
