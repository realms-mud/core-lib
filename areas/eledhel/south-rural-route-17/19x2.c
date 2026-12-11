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
        "north");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addFeature("/lib/environment/features/trees/serviceberry-stand.c",
        "east");
    addExit("west", "/areas/eledhel/south-rural-route-17/18x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-17/20x2.c");
}
