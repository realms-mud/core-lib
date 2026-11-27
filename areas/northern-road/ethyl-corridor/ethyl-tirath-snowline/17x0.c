//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addItem("/lib/environment/items/objects/rain-cistern.c", "south");
    addDecorator("forest trail east-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/16x0.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/18x0.c");
}
