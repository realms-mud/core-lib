//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior north wall entry");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");

    addExit("up", "/areas/eledhel/southern-city/halls-of-justice/3x3.c");
    addExit("north", "/areas/eledhel/under-city/southern-drains/12x5.c");
}
