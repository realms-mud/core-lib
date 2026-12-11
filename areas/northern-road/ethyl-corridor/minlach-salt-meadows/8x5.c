//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Alder shade shelters the hamlet footpath");
    addFeature("/lib/environment/features/trees/alder-stand.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addDecorator("village road T-east");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/9x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x4.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x6.c");
}
