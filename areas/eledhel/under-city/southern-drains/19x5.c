//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The cellar stair beside the eastern culvert");
    addDecorator("ruined interior south-west corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "west");

    addExit("west", "/areas/eledhel/under-city/southern-drains/18x5.c");
    addExit("south", "/areas/eledhel/under-city/southern-drains/19x6.c");
}
