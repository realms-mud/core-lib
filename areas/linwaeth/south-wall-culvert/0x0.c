//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/dungeon.c");
    setShortDescription("The low western mouth beneath Linwaeth's wall");
    addDecorator("ruined interior floor");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addExit("up", "/areas/linwaeth/11x7.c");
    addExit("east", "/areas/linwaeth/south-wall-culvert/1x0.c");
}
