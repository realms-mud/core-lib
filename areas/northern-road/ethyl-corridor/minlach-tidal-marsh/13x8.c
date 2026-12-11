//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "east");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addDecorator("farm path west dead end");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x8.c");
}
