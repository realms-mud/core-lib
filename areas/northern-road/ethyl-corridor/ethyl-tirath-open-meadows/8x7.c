//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner NE");
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/agriculture/threshing-floor.c",
        "north");
    addItem("/lib/environment/items/objects/hay-bale.c", "south");
    addItem("/lib/environment/items/objects/feeding-trough.c", "east");
    addItem("/lib/environment/items/objects/wheelbarrow.c", "west");
    addObject("/areas/northern-road/ethyl-corridor/"
        "ethyl-tirath-open-meadows/characters/erien-pell.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x7.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x6.c");
}
