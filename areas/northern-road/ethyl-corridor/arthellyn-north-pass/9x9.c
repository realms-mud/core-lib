//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/promontory.c", "south");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "east");
    addItem("/lib/environment/items/objects/flagpole.c", "north");
    addDecorator("rocky shore");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/10x9.c");
}
