//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/landforms/cliff.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "south");
    addDecorator("village east-west road");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/13x8.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x8.c");
    addClue("signal code", "checkSignalCode",
        "A weathered slate gives the Arthellyn road signal: a blue field "
        "with a white bar means the pass is open. Red means hold traffic "
        "for a guide. The old instructions are still legible.");
}
