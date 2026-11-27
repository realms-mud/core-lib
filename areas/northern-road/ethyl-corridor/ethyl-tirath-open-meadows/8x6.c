//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SW");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");

    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/7x6.c");
}
