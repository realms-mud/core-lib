//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The northern milestone at the marsh boundary");
    addFeature("/lib/environment/features/paths/road.c");
    addItem("/lib/environment/items/objects/milestone.c", "west");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x0.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x9.c");
}
