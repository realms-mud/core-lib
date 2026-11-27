//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
    "investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/landforms/ridge.c", "east");
    addDecorator("village road corner SW");
    addObject("/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "characters/ilsa-garth.c");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/17x6.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/18x7.c");
    addLowerPinClue("quarry paint", "matchQuarryPaint",
        "Blue paint on the quarry cart's hub matches the scrape on the "
        "split signal pin. The wheel's stone-dust trail leads back toward "
        "the dressing floor.");
}
