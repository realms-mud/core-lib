//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addItem("/lib/environment/items/objects/bucket.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x6.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x6.c");
}
