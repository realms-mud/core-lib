//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village east-west road");
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/landforms/bluff.c", "north");
    addFeature("/lib/environment/features/trees/fir-stand.c", "west");
    addItem("/lib/environment/items/objects/sighting-tube.c", "east");
    addItem("/lib/environment/items/objects/signPost.c", "south");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/19x2.c");
}
