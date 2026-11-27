//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "none");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x5.c");
}
