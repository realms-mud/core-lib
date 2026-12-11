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
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addItem("/lib/environment/items/objects/feeding-trough.c", "south");
    addFeature("/lib/environment/features/plants/rye-field.c", "south");

    addExit("west", "/areas/eledhel/south-rural-route-06/3x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-06/5x2.c");
}
