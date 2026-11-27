//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setShortDescription("The Listener's marked sink");
    addDecorator("forest trail south");
    addFeature("/lib/environment/features/landforms/sinkhole.c", "north");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "west");
    setEncounterLevel(10);
    addRandomCreature(({ "boar", "black bear" }));
    addExit("south",
        "/areas/eledhel/west-rural-two/deep-wilds-one/2x1.c");
}
