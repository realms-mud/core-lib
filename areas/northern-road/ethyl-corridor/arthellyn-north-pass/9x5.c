//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addFeature("/lib/environment/features/landforms/hollow.c", "west");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addDecorator("forest trail east");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/10x5.c");
}
