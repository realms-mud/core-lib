//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/wagon.c", "south");
    addDecorator("village east-west road");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x8.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/14x8.c");
}
