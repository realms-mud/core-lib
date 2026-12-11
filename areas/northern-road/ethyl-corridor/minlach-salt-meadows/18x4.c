//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A stone drainage channel enters the sea dike");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x4.c");
}
