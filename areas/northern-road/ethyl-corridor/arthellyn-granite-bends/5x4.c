//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/landforms/crag.c", "west");
    addItem("/lib/environment/items/objects/iron-cotter-pin.c", "east");
    addDecorator("village north-south road");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/5x5.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/5x3.c");
}
