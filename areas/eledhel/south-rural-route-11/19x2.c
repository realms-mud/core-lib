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
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addItem(
        "/areas/eledhel/south-rural-route-11/items/wool-tally-tag.c",
        "south");
    addObject("/areas/eledhel/south-rural-route-11/characters/jem.c");
    addExit("west", "/areas/eledhel/south-rural-route-11/18x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-11/20x2.c");
}
