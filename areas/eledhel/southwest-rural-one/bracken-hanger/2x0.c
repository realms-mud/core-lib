//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A coppice ride passes a stack of cut hazel");
    addDecorator("forest trail T-north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addExit("west",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x0.c");
    addExit("east",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x0.c");
    addExit("south",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x1.c");
}
