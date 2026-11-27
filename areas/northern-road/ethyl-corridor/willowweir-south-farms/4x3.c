//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "east");
    addItem("/lib/environment/items/objects/feeding-trough.c", "north");
    addDecorator("village road corner NE");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/4x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-farms/5x3.c");
}
