//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/trees/fir-stand.c", "north");
    addItem("/lib/environment/items/objects/hunter-shelter.c", "west");
    addItem("/lib/environment/items/objects/signPost.c", "south");
    addObject("/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/characters/"
        "halen-vire.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/9x7.c");
}
