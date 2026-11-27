//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/"
    "ethyl-tirath-open-meadows/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner NE");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addFeature("/lib/environment/features/trees/willow-stand.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "south");

    addClue("spring lip", "inspectSpringSource",
        "The water runs clear where it wells through the stones. "
        "The upper lip is sound, and a narrow runlet leads north "
        "toward the lower meadow.");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x6.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/7x5.c");
}
