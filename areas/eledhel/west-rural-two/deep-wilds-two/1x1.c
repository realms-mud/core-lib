//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The quiet divide trail");
    addDecorator("forest trail T-south");
    addFeature("/lib/environment/features/trees/oak-stand.c", "south");
    addExit("west",
        "/areas/eledhel/west-rural-two/deep-wilds-two/0x1.c");
    addExit("north",
        "/areas/eledhel/west-rural-two/deep-wilds-two/1x0.c");
    addExit("east",
        "/areas/eledhel/west-rural-two/deep-wilds-two/2x1.c");
    addNonCombatCreature(({ "white-tail deer", "red fox" }));
}
