//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A field drain cuts beneath the old drove");
    addFeature("/lib/environment/features/paths/road.c");
    addFeature("/lib/environment/features/water/field-drain.c", "west");
    addDecorator("village north-south road");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x1.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x3.c");
}
