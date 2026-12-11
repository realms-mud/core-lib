//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addFeature("/lib/environment/features/landforms/dell.c", "west");
    addItem("/lib/environment/items/objects/water-trough.c", "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "east");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/9x0.c");
}
