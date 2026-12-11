//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addDecorator("village road T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/11x8.c");
}
