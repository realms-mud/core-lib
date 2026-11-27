//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A bracken ride ends at a coppiced ash bank");
    addDecorator("forest trail north-east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/vegetation/ash-coppice.c",
        "south");
    addExit("north",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x1.c");
    addExit("east",
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x2.c");
}
