//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/landforms/promontory.c", "south");
    addFeature("/lib/environment/features/landforms/mountain.c", "north");
    addItem("/lib/environment/items/objects/flagpole.c", "west");
    addDecorator("forest trail east");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/10x9.c");
}
