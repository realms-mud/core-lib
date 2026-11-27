//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The beechfall ridge");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/trees/beech-stand.c", "north");
    addExit("west",
        "/areas/eledhel/west-rural-two/deep-wilds-two/2x1.c");
    addExit("east",
        "/areas/eledhel/west-rural-two/deep-wilds-two/4x1.c");
    setEncounterLevel(10);
    addRandomCreature(({ "boar", "black bear" }));
}
