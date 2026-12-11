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
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addItem("/lib/environment/items/objects/water-trough.c", "north");
    addObject("/areas/eledhel/south-rural-route-17/characters/mireth.c");
    addExit("west", "/areas/eledhel/south-rural-route-17/8x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-17/10x2.c");
}
