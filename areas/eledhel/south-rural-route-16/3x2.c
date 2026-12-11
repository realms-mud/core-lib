//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addItem(
        "/areas/eledhel/south-rural-route-16/items/oelthir-shrine.c",
        "north");
    addObject(
        "/areas/eledhel/south-rural-route-16/characters/sileth.c");
    addExit("west", "/areas/eledhel/south-rural-route-16/2x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-16/4x2.c");
}
