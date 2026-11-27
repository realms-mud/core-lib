//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The western branch of the public culvert");
    addDecorator("ruined interior west T-intersection");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");

    addExit("south", "/areas/eledhel/under-city/southern-drains/12x4.c");
    addExit("north", "/areas/eledhel/under-city/southern-drains/12x6.c");
    addExit("west", "/areas/eledhel/under-city/southern-drains/11x5.c");
}
