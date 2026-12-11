//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A footpath skirts the spring's wet bank");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/7x6.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/6x5.c");
}
