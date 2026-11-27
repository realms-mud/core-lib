//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The junction to the old cellar passage");
    addDecorator("ruined interior north-east corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "drain-dry-shelf.c", "south");

    addExit("north", "/areas/eledhel/under-city/southern-drains/16x7.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/17x6.c");
}
