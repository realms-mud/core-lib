//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Peat cutters' path above the wet ground");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "south");
    addFeature("/lib/environment/features/paths/path.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/11x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/9x8.c");
}
