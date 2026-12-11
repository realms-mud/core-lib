//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The raised drove descends toward the salt pans");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/landforms/basin.c", "south");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x1.c");
}
