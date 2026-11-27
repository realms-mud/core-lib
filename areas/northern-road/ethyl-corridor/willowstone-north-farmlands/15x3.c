//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/stone-pile.c", "north");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x4.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/16x3.c");
}
