//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addItem("/lib/environment/items/objects/hay-bale.c", "north");
    addNonCombatCreature(({ "farmer" }));
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-02/22x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-02/24x2.c");
}
