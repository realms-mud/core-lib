//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A stone channel keeps the road above floodwater");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addObject("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/dorran-hask.c");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x8.c");
}
