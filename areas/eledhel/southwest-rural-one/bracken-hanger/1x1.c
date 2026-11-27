//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The charcoal hut stands beside a cool ash clamp");
    addDecorator("forest trail intersection");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/vegetation/ash-coppice.c",
        "west");
    addExit("north",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x0.c");
    addExit("east",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x1.c");
    addExit("south",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x2.c");
    addExit("west",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x1.c");
}
