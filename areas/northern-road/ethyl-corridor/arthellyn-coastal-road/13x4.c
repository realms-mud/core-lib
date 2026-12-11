//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/vale.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x4.c");
}
