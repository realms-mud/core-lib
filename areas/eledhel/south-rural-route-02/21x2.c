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
    addFeature("/lib/environment/features/water/river-with-bridge.c",
        "south");
    addFeature("/lib/environment/features/water/stream.c", "north");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-02/20x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-02/22x2.c");
}
