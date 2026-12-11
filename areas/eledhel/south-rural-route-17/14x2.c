//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("farm track east-west");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addItem("/lib/environment/items/objects/well.c", "north");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addNonCombatCreature(({ "farmer" }));
    addExit("west", "/areas/eledhel/south-rural-route-17/13x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-17/15x2.c");
}
