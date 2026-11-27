//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The black-water ledge");
    addDecorator("forest trail T-south");
    addFeature("/lib/environment/features/landforms/crag.c",
        "north");
    addExit("west",
        "/areas/eledhel/west-rural-two/deep-wilds-one/1x1.c");
    addExit("north",
        "/areas/eledhel/west-rural-two/deep-wilds-one/2x0.c");
    addExit("east",
        "/areas/eledhel/west-rural-two/deep-wilds-one/3x1.c");
    addNonCombatCreature(({ "raccoon", "mink", "otter" }));
}
