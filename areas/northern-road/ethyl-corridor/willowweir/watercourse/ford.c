//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/water/stream.c", "north");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "east");
    addDecorator("village road corner NW");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/ford-mouth.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/north-shingle.c");
}
