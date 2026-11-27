//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "center");
    addFeature("/lib/environment/features/water/stream.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/ethyl-tirath/approach/12x6.c");
    addExit("west", "/areas/ethyl-tirath/approach/10x6.c");
}
