//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/landforms/cliff.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "east");
    addDecorator("village east-west road");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x9.c");
    addClue("upper pin", "checkUpperPin",
        "The upper staff ring is sound, but its lower retaining pin has "
        "split. The flag can be moved to the upper ring without entering "
        "the wagon track; the lower ring should remain marked for repair.");
}
