//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addDecorator("village east-west road");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/return-rail.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/shelter.c");
}
