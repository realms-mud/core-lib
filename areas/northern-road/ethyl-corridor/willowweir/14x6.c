//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "southwest");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir/15x6.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir/13x6.c");
}
