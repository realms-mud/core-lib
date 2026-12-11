//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail north-east");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/objects/fox-tracks.c", "southeast");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/18x6.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/19x7.c");
}
