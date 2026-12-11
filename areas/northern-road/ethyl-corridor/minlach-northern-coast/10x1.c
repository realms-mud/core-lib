//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/trees/fir-stand.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addItem("/lib/environment/items/objects/hunter-shelter.c", "west");
    addItem("/lib/environment/items/lighting/camp-fire.c", "south");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/11x1.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/9x1.c");
}
