//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The spring's narrow runnel toward the creek");
    addFeature("/lib/environment/features/water/spring.c");
    addFeature("/lib/environment/features/paths/path.c");
    addDecorator("village north-south road");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/6x4.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/6x6.c");
}
