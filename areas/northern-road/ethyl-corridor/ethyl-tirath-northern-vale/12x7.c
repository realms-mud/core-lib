//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/plants/common-root-beds.c",
        "west");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/12x8.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/13x7.c");
}
