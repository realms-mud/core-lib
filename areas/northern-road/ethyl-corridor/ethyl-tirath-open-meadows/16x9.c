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
    addDecorator("village road corner NW");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x9.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x8.c");
}
