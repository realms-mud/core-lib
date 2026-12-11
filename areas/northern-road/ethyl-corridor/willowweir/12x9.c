//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addItem("/lib/environment/items/objects/milestone.c", "northwest");
    addDecorator("village road corner SW");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir/11x9.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowweir-south-farms/12x0.c");
}
