//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior north entry alcove");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");

    addExit("up",
        "/areas/eledhel/southern-city/church-of-ilyrth/1x3.c");
    addExit("north", "/areas/eledhel/under-city/southern-cistern/0x1.c");
}
