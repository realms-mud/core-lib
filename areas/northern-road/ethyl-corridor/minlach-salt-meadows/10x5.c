//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A shallow basin catches the spring tides");
    addFeature("/lib/environment/features/landforms/basin.c", "south");
    addFeature("/lib/environment/features/paths/path.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/11x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/9x5.c");
}
