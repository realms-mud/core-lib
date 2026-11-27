//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setShortDescription("The dry bowl");
    addDecorator("forest trail north");
    addFeature("/lib/environment/features/landforms/sinkhole.c", "north");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "east");
    addExit("north",
        "/areas/eledhel/west-rural-two/deep-wilds-two/3x1.c");
    setEncounterLevel(10);
    addRandomCreature(({ "wolverine", "black bear" }));
}
