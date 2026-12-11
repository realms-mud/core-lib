//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "east");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/8x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/7x7.c");
}
