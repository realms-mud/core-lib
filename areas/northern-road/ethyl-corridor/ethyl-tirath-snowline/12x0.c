//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "south");
    addDecorator("hill trail north-east bend");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/12x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/13x0.c");
}
