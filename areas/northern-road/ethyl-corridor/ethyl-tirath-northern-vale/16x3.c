//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addItem("/lib/environment/items/objects/signPost.c", "south");
    addDecorator("village road T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/15x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/16x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/17x3.c");
}
