//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/well.c", "south");
    addDecorator("village road intersection");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/8x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/6x2.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/7x1.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/7x3.c");
}
