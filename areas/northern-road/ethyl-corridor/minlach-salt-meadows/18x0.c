//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A stream cuts through the eastern saltings");
    addFeature("/lib/environment/features/water/stream.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x0.c");
}
