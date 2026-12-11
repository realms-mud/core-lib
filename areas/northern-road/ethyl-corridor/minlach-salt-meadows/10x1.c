//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The old saltern track climbs from the shore");
    addFeature("/lib/environment/features/paths/path.c");
    addItem("/lib/environment/items/objects/signPost.c", "west");
    addDecorator("village north-south road");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x0.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x2.c");
}
