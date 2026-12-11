//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The east pasture gate opens onto the keep approach.");
    addDecorator("village road T-west");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/18x5.c");
    addExit("east", "/areas/eledhel/hadrath/grounds/0x2.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/19x4.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/19x6.c");
}
