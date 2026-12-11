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
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "north");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addObject(
        "/areas/eledhel/south-rural-route-16/characters/dairwen.c");
    addExit("west", "/areas/eledhel/south-rural-route-16/11x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-16/13x2.c");
}
