//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/knoll.c", "south");
    addItem("/lib/environment/items/objects/feeding-trough.c", "north");
    setEncounterLevel(2);
    addRandomCreature(({ "white-tail deer" }));
    addExit("west", "/areas/eledhel/south-rural-route-14/20x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/22x2.c");
}
