//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/landforms/hollow.c", "north");
    addItem("/lib/environment/items/objects/paired-climbing-ropes.c", "south");
    addItem("/lib/environment/items/lighting/lantern.c", "west");
    addDecorator("forest trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/11x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/9x3.c");
}
