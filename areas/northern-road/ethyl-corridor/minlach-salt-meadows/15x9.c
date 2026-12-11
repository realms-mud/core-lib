//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The boundary stone separates crown and common");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "east");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/14x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/16x9.c");
}
