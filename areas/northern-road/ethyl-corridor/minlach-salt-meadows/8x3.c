//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A tidal creek divides the salt grass");
    addFeature("/lib/environment/features/water/tidal-pool.c", "north");
    addFeature("/lib/environment/features/paths/path.c");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x4.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/9x3.c");
}
