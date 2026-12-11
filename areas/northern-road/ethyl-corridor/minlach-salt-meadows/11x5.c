//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A track joins the causeway from Halidhen");
    addFeature("/lib/environment/features/paths/path.c");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x5.c");
}
