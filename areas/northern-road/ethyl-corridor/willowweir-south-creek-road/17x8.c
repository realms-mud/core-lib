//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addItem("/lib/environment/items/lighting/lantern.c", "west");
    addDecorator("village road corner SE");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x8.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x9.c");
}
