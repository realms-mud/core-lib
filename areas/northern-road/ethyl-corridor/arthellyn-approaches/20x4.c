//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addItem("/lib/environment/items/military/signal-fire.c", "east");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/20x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/19x4.c");
}
