//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The west brook track enters the southern wood edge.");
    addDecorator("village road T-east");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("east", "/areas/eledhel/hadrath/watchlands/1x6.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/0x5.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/0x7.c");
    setEncounterLevel(3);
    addRandomCreature(({ "red fox", "white-tail deer" }));
}
