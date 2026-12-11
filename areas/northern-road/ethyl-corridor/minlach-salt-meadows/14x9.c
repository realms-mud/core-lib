//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A hummock shelters the lower grazing ground");
    addFeature("/lib/environment/features/landforms/hummock.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x9.c");
}
