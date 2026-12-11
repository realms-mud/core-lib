//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A hummock rises above the eastern salt grass");
    addFeature("/lib/environment/features/paths/road.c");
    addFeature("/lib/environment/features/landforms/hummock.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x0.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x0.c");
}
