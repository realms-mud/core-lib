//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addDecorator("village east-west road");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/return-post.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/low-bridge.c");
}
