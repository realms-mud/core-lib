//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/tundra.c");
    addFeature("/lib/environment/features/landforms/promontory.c", "north");
    addItem("/lib/environment/items/objects/sighting-tube.c", "south");
    addDecorator("forest trail east");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/10x1.c");
}
