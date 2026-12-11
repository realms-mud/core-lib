//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A fresh pen stands in the former mustering enclosure.");
    addDecorator("village road T-south");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/14x9.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/16x9.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/15x8.c");
    setEncounterLevel(4);
    addRandomCreature(({ "red fox", "white-tail deer", "raccoon" }));
}
