//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c",
        "center");
    addItem("/lib/environment/items/objects/hitching-post.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/ethyl-tirath/camp/4x5.c");
    addExit("east", "/areas/ethyl-tirath/camp/6x5.c");
    addExit("north", "/areas/ethyl-tirath/camp/command/0x0.c");
}
