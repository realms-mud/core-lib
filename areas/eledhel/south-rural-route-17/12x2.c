//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("farm track east-west");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/oak-stand.c", "north");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "south");
    addNonCombatCreature(({ "red squirrel", "chipmunk" }));
    addExit("west", "/areas/eledhel/south-rural-route-17/11x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-17/13x2.c");
}
