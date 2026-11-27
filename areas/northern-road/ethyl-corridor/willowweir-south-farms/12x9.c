//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "none");
    addFeature("/lib/environment/features/landforms/vale.c", "west");
    addItem("/lib/environment/items/objects/milestone.c", "east");
    addDecorator("village road corner SE");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x0.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/13x9.c");
}
