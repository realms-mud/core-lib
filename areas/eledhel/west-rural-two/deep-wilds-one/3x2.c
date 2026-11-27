//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setShortDescription("The cold spring shelf");
    addDecorator("forest trail north");
    addFeature("/lib/environment/features/water/spring.c", "east");
    addFeature("/lib/environment/features/landforms/crag.c",
        "west");
    addExit("north",
        "/areas/eledhel/west-rural-two/deep-wilds-one/3x1.c");
    addNonCombatCreature(({ "white-tail deer", "raccoon" }));
}
