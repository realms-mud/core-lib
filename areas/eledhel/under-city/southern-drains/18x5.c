//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("A low cellar corridor beside the culvert");
    addDecorator("ruined interior east-west hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "drain-dry-shelf.c", "south");

    addExit("west", "/areas/eledhel/under-city/southern-drains/17x5.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/19x5.c");
}
