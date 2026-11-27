//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The chalk-bank trail climbs toward the coppice edge");
    addDecorator("forest trail T-south");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addExit("north",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x1.c");
    addExit("east",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x2.c");
    addExit("west",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x2.c");
}
