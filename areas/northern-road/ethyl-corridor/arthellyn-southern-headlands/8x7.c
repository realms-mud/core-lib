//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("forest trail east");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/bluff.c", "west");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x7.c");
}
