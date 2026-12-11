//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The eastward road passes a salt tally notice");
    addItem("/lib/environment/items/objects/signPost.c", "south");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x0.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x0.c");
}
