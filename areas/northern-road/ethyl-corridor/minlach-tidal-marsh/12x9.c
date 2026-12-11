//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addDecorator("village road corner SE");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x0.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/13x9.c");
}
