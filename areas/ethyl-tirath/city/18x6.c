//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");
    addDecorator("path");
    addObject("/areas/ethyl-tirath/city/characters/harbor-sentry.c");
    addExit("west", "/areas/ethyl-tirath/camp/7x6.c");
    addExit("south", "/areas/ethyl-tirath/city/18x5.c");
}
