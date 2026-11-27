//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "south");
    addDecorator("forest trail west");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/17x2.c");
}
