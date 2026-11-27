//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("A dry ledge beside the runoff channel");
    addDecorator("ruined interior south-west corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "south");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "drain-dry-shelf.c", "east");
    addObject("/areas/eledhel/under-city/southern-drains/characters/"
        "sabeth.c");
    addObject("/areas/eledhel/under-city/southern-drains/characters/"
        "pinch.c");
    addObject("/areas/eledhel/under-city/southern-drains/characters/"
        "duchess.c");

    addExit("west", "/areas/eledhel/under-city/southern-drains/10x6.c");
    addExit("south", "/areas/eledhel/under-city/southern-drains/11x7.c");
}
