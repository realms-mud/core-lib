//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/signPost.c", "west");
    addDecorator("village road T-north");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x7.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/13x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/11x8.c");
}
