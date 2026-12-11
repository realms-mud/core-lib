//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/landforms/hillock.c", "south");
    addItem("/lib/environment/items/objects/stone-pile.c", "northeast");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x8.c");
}
