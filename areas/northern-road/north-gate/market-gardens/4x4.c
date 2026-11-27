//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");

    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "south");
    addItem("/lib/environment/items/objects/broken-cart.c", "east");
    setEncounterLevel(2);
    addRandomCreature(({ "groundhog", "gopher", "raccoon" }));

    addDecorator("village road corner NW");

    addExit("north", "/areas/northern-road/north-gate/market-gardens/4x3.c");
    addExit("west", "/areas/northern-road/north-gate/market-gardens/3x4.c");
}
