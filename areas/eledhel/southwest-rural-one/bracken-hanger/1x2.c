//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A shallow chalk cut holds a charcoal track");
    addDecorator("forest trail T-south");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addExit("north",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x1.c");
    addExit("east",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x2.c");
    addExit("west",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x2.c");
}
