//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "south");
    addDecorator("forest trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/11x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/9x7.c");
}
