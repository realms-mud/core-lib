//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The narrow western return culvert");
    addDecorator("ruined interior north-west corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "west");

    addExit("north", "/areas/eledhel/under-city/southern-drains/11x6.c");
    addExit("west", "/areas/eledhel/under-city/southern-drains/10x7.c");
}
