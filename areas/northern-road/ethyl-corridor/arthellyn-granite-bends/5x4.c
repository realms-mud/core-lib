//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/landforms/crag.c", "west");
    addFeature("/lib/environment/features/quarries/sandstone.c", "southeast");
    addItem("/lib/environment/items/objects/iron-cotter-pin.c", "east");
    addDecorator("village north-south road");
    addLowerPinClue("split pin half", "findSplitPinHalf",
        "The pin's jagged break is old enough for dust to cling to it. "
        "A line of blue quarry paint has been scraped from one side.");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/5x5.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/5x3.c");
}
