//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "coyote", "gray wolf" }));
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("Fresh hurdle marks cross the old muster-ground clearing.");
    addDecorator("village road T-south");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/11x9.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/13x9.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/12x8.c");
}
