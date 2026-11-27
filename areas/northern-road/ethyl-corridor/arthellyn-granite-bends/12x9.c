//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/landforms/ridge.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "east");
    addDecorator("village north-south road");

    addExit("south", "/areas/arthellyn/grounds/24x4.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/12x8.c");
}
