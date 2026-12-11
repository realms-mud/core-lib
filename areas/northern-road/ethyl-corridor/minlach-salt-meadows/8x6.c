//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Willows lean over the sheep-fold track");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addDecorator("village road corner NW");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/7x6.c");
}
