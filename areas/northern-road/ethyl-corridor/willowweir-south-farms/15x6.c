//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/trees/apple-stand.c", "south");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/15x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/14x6.c");
}
