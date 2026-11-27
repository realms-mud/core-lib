//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The stag's dawn ride crosses a patch of open ground");
    addDecorator("forest trail intersection");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addExit("north",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x0.c");
    addExit("east",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x1.c");
    addExit("south",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x2.c");
    addExit("west",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x1.c");
}
