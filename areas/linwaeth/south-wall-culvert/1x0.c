//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/dungeon.c");
    setShortDescription("The narrow run beneath the south wall");
    addDecorator("ruined interior floor");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "south");
    setEncounterLevel(1);
    addRandomCreature(({ "rat" }));
    addExit("west", "/areas/linwaeth/south-wall-culvert/0x0.c");
    addExit("east", "/areas/linwaeth/south-wall-culvert/2x0.c");
}
