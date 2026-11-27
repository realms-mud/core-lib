//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "none");
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/20x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/18x8.c");
}
