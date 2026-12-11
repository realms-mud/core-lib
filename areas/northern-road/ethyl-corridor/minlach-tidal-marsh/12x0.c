//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/road.c");
    addItem("/lib/environment/items/objects/milestone.c", "west");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/13x0.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x9.c");
}
