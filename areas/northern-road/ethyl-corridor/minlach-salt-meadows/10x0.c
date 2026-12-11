//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The Ninefold's first collapsed salt pan");
    addItem("/lib/environment/items/marine/tide-marker.c", "north");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addDecorator("farm track north-south");
    addExit("north", "/areas/northern-road/ethyl-corridor/"
        "minlach-salt-meadows/ninefold/0x0.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x1.c");
}
