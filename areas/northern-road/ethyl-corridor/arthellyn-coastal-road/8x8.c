//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/marine/mooring-post.c", "south");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/8x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x8.c");
}
