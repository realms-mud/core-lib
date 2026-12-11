//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The Minlach north gate meets the raised drove");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addItem("/lib/environment/items/objects/milestone.c", "south");
    addDecorator("village road corner SE");
    addExit("south", "/areas/minlach/1x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x9.c");
}
