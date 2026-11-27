//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addItem("/lib/environment/items/objects/hay-bale.c", "north");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/20x9.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/19x8.c");
}
