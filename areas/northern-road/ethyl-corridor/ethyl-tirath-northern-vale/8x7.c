//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/agriculture/threshing-floor.c",
        "north");
    addItem("/lib/environment/items/objects/wheelbarrow.c", "west");
    addItem("/lib/environment/items/objects/hay-bale.c", "south");
    addItem("/lib/environment/items/objects/water-trough.c", "east");
    addObject("/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/characters/"
        "lethia-var.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/9x7.c");
}
