//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addFeature("/lib/environment/features/plants/raspberry-canes.c", "north");
    addNonCombatCreature(({ "farmer", "fisherman" }));

    addExit("west", "/areas/eledhel/south-rural-route-06/22x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-06/24x2.c");
}
