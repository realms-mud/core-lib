//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A path crosses the public samphire beds");
    addFeature("/lib/environment/features/paths/well-travelled-path.c");
    addFeature("/lib/environment/features/plants/common-pulse-rows.c",
        "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x8.c");
}
