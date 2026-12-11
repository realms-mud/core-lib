//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/trees/linden-stand.c", "north");
    addItem("/lib/environment/items/crafts/beehive.c", "south");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/8x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/9x8.c");
}
