//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A narrow path passes an old horse grave beneath the trees.");
    addDecorator("village road T-south");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/5x9.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/7x9.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/6x8.c");
}
