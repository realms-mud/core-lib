//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addFeature("/lib/environment/features/trees/apple-stand.c", "south");
    addDecorator("village tree");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/10x1.c");
}
