//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/12x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/10x1.c");
}
