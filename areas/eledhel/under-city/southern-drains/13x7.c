//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior east-west hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");

    addExit("west", "/areas/eledhel/under-city/southern-drains/12x7.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/14x7.c");
}
