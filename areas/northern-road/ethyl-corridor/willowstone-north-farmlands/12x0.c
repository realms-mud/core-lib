//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "none");
    addFeature("/lib/environment/features/landforms/vale.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "west");
    addDecorator("village north-south road");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x1.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x9.c");
}
