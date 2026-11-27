//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "east");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x4.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x5.c");
}
