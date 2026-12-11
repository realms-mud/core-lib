//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A fieldstone wall hems in the outer folds");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c", "north");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x7.c");
}
