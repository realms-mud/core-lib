//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A badger sett opens beneath a beech root");
    addDecorator("forest trail T-east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addExit("north",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x0.c");
    addExit("south",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x2.c");
    addExit("west",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x1.c");
}
