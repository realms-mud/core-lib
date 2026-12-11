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
    addFeature("/lib/environment/features/landforms/vale.c", "south");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x2.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x1.c");
}
