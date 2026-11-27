//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/landforms/cliff.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "east");
    addObject("/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "characters/mairen-thal.c");
    addDecorator("village road corner SW");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/14x8.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x9.c");
}
