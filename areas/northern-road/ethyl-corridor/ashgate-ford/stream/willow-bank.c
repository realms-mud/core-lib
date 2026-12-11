//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/trees/willow-stand.c", "north");
    addFeature("/lib/environment/features/water/stream.c", "west");
    addDecorator("village east-west road");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/reed-bend.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/stone-weir.c");
}
