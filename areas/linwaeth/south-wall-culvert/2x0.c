//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/dungeon.c");
    setShortDescription("The dry pocket below the market-side paving");
    addDecorator("ruined interior floor");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "west");
    addItem("/areas/linwaeth/items/fitch-culvert-stash.c", "north");
    addExit("west", "/areas/linwaeth/south-wall-culvert/1x0.c");
    addExit("up", "/areas/linwaeth/11x5.c");
}
