//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A low knoll overlooks the salt-house road");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x3.c");
}
