//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/landforms/vale.c", "east");
    addItem("/lib/environment/items/objects/milestone.c", "west");
    addDecorator("village north-south road");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x1.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/12x9.c");
}
