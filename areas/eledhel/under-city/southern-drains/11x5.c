//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The Craft Row runoff channel");
    addDecorator("ruined interior east-west hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "west");

    addExit("west", "/areas/eledhel/under-city/southern-drains/10x5.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/12x5.c");
}
