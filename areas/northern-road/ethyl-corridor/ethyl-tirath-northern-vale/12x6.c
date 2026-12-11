//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "west");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/13x6.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/12x5.c");
}
