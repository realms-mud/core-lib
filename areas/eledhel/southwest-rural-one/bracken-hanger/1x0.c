//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("Ash stools mark the coppice ride");
    addDecorator("forest trail T-north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/vegetation/ash-coppice.c",
        "north");
    addExit("west",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x0.c");
    addExit("east",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x0.c");
    addExit("south",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x1.c");
}
