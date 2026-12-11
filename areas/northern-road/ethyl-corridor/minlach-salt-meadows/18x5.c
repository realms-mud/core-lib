//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The east track skirts Hamm's peat bank");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "east");
    addDecorator("village road corner NW");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x4.c");
}
