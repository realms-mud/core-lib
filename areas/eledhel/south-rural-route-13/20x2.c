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
    addFeature("/lib/environment/features/plants/raspberry-canes.c", "south");
    addFeature("/lib/environment/features/landforms/hummock.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "east");
    setEncounterLevel(2);
    addRandomCreature(({ "white-tail deer" }));
    addExit("west", "/areas/eledhel/south-rural-route-13/19x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-13/21x2.c");
}
