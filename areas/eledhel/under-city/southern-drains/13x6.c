//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior west wall entry");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "west");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "bronze-wall-rod.c", "north");

    addExit("west", "/areas/eledhel/under-city/southern-drains/12x6.c");
}
