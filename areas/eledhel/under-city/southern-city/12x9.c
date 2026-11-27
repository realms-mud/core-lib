//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/under-city/underCityRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior north-south hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addExit("south", "/areas/eledhel/under-city/southern-city/12x8.c");
    addExit("north", "/areas/eledhel/under-city/central-city/12x0.c");
}
