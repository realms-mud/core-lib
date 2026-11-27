//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addDecorator("forest trail east-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/16x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/18x2.c");
}
