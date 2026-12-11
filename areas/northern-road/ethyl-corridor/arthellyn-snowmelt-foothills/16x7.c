//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x7.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/17x7.c");
}
