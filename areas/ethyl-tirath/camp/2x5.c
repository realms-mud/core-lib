//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c",
        "center");
    addFeature("/lib/environment/features/trees/willow-stand.c", "north");
    addDecorator("village road intersection");
    addExit("west", "/areas/ethyl-tirath/camp/1x5.c");
    addExit("east", "/areas/ethyl-tirath/camp/3x5.c");
    addExit("north", "/areas/ethyl-tirath/camp/2x6.c");
    addExit("south", "/areas/ethyl-tirath/camp/2x4.c");
}
