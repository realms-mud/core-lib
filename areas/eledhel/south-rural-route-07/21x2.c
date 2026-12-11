//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/hazel-stand.c", "south");
    addItem("/lib/environment/items/objects/iron-cotter-pin.c", "north");
    addItem("/lib/environment/items/crafts/flour-sack.c", "east");
    setEncounterLevel(3);
    addRandomCreature(({ "white-tail deer", "dog" }));
    addExit("west", "/areas/eledhel/south-rural-route-07/20x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-07/22x2.c");
}
