//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addDecorator("village road T-south");
    addExit("west", "/areas/eledhel/south-rural-route-02/11x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-02/13x2.c");
    addExit("south", "/areas/eledhel/estates/llenwych/grounds/0x2.c");
}
