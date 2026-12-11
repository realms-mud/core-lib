//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A stone pile marks a low place in the dike");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "west");
    addDecorator("village road corner NW");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x7.c");
}
