//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The southern bend of the public runoff");
    addDecorator("ruined interior north-east corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");

    addExit("north", "/areas/eledhel/under-city/southern-drains/10x6.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/11x7.c");
}
