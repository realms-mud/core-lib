//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c",
        "center");
    addItem("/lib/environment/items/furniture/long-table.c", "north");
    addItem("/lib/environment/items/lighting/camp-fire.c", "south");
    addDecorator("village road corner NW");
    addExit("north", "/areas/ethyl-tirath/camp/3x5.c");
    addExit("west", "/areas/ethyl-tirath/camp/2x4.c");
}
