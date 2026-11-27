//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior south-east corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");

    addExit("south", "/areas/eledhel/under-city/southern-cistern/0x1.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/12x6.c");
}
