//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/trees/apple-stand.c", "north");
    addDecorator("village east-west road");
    addNonCombatCreature(({ "white-tail deer" }));
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/14x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/16x5.c");
}
