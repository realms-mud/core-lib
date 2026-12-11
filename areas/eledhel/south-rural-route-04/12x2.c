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
    addFeature("/lib/environment/features/landforms/hillock.c", "south");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addItem("/lib/environment/items/crafts/wine-press.c", "south");
    addItem("/lib/environment/items/crafts/produce-bin.c", "south");
    addItem("/lib/environment/items/objects/packing-crate.c", "north");
    addNonCombatCreature(({ "farmer" }));
    addExit("west", "/areas/eledhel/south-rural-route-04/11x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-04/13x2.c");
}
