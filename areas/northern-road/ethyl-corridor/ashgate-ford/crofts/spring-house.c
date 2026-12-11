//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addItem("/lib/environment/items/objects/water-trough.c", "east");
    addDecorator("village road corner SE");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/lamb-fold.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/oat-close.c");
}
