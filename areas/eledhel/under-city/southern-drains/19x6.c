//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The stair to the Sounding Line's back store");
    addDecorator("ruined interior north wall entry");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addItem("/lib/environment/items/lighting/lantern.c", "east");

    addExit("north", "/areas/eledhel/under-city/southern-drains/19x5.c");
    addExit("up", "/areas/eledhel/southern-city/inn/1x0.c");
}
