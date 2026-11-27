//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addDecorator("forest trail east-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/16x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/18x2.c");
}
