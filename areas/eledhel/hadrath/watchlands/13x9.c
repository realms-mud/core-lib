//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The old muster ground's cooking stones show recent ash.");
    addDecorator("village road T-south");
    addExit("down", "/areas/eledhel/hadrath/old-muster-ground/0x0.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/12x9.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/14x9.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/13x8.c");
}
