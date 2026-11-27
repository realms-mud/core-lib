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
    addItem("/lib/environment/items/lighting/sconce.c", "west");
    addExit("north", "/areas/eledhel/under-city/southern-city/12x6.c");
    addExit("south", "/areas/eledhel/under-city/southern-city/12x4.c");
}
