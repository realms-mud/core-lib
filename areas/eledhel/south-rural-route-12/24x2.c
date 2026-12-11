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
    addFeature("/lib/environment/features/plants/rye-field.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addExit("west", "/areas/eledhel/south-rural-route-12/23x2.c");
    addExit("east", "/areas/eledhel/southwest-rural-five/0x4.c");
}
