//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/tor.c", "west");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addDecorator("hill trail north-east bend");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/12x7.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/13x8.c");
}
