//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail south-east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/landforms/mound.c", "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "northwest");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/13x3.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/12x4.c");
}
