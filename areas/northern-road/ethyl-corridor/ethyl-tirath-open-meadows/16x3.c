//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/17x3.c");
}
