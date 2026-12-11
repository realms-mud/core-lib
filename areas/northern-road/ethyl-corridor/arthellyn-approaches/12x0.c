//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "south");
    addItem("/lib/environment/items/objects/milestone.c", "north");
    addDecorator("village north-south road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/12x1.c");
    addExit("north", "/areas/arthellyn/grounds/0x4.c");
}
