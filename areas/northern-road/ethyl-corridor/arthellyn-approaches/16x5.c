//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");
    addFeature("/lib/environment/features/landforms/ridge.c", "south");
    addDecorator("village road corner SW");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/15x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/16x4.c");
}
