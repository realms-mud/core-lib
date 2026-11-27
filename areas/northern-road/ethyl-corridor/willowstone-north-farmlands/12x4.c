//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x4.c");
}
