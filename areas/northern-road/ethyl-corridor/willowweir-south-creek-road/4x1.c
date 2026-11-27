//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/clothesline.c", "north");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/4x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/5x1.c");
}
