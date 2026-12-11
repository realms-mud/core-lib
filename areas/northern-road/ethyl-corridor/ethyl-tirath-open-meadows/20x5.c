//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "east");
    addNonCombatCreature(({ "otter" }));
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/19x5.c");
}
