//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "none");
    addFeature("/lib/environment/features/landforms/vale.c", "north");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addItem("/lib/environment/items/objects/milestone.c", "east");
    addDecorator("village north-south road");
    addExit("north", "/areas/ethyl-tirath/approach/12x8.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/12x0.c");
}
