//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addItem("/lib/environment/items/lighting/lantern.c", "west");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/18x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x7.c");
}
