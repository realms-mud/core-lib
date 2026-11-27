//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A low path skirts the northern coppice stools");
    addDecorator("forest trail T-west");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addExit("north",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x0.c");
    addExit("east",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x1.c");
    addExit("south",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x2.c");
}
