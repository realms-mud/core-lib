//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The coppice falls away at a sheltered charcoal hollow");
    addDecorator("forest trail north-west");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addExit("north",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x1.c");
    addExit("west",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x2.c");
}
