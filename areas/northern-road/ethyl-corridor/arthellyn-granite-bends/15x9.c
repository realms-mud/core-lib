//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/landforms/cliff.c", "east");
    addDecorator("village road corner NE");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x8.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/16x9.c");
    addClue("blind approach", "checkBlindApproach",
        "From this lower turn the flagstaff disappears behind the granite "
        "wall. A line of blue paint on the opposite rock marks the safe "
        "sightline from the higher shelf.");
}
