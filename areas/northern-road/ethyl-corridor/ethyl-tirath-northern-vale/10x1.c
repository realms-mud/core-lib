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
    addFeature("/lib/environment/features/water/spring.c", "north");
    addItem("/lib/environment/items/objects/well.c", "west");
    addItem("/lib/environment/items/objects/bucket.c", "south");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/11x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/9x1.c");
}
