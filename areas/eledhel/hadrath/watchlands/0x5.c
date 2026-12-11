//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The west lane descends to a shallow pasture ford.");
    addDecorator("village road T-east");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("east", "/areas/eledhel/hadrath/watchlands/1x5.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/0x4.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/0x6.c");
}
