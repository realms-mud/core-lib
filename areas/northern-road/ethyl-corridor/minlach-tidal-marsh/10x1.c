//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c");
    addItem("/lib/environment/items/marine/tide-marker.c", "west");
    addDecorator("farm track T-east");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/10x0.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/10x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/11x1.c");
}
