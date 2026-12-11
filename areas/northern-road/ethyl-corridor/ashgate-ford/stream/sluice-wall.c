//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/water/stream.c", "south");
    addItem("/lib/environment/items/objects/wooden-fence.c", "east");
    addDecorator("village north-south road");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/ford-stones.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/reed-bend.c");
}
