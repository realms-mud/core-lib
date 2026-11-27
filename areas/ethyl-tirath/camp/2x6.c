//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/water/stream.c", "east");
    addItem("/lib/environment/items/objects/rain-cistern.c", "west");
    addItem("/lib/environment/items/furniture/washstand.c", "south");
    addDecorator("village road corner SW");
    addExit("south", "/areas/ethyl-tirath/camp/2x5.c");
    addExit("west", "/areas/ethyl-tirath/camp/1x6.c");
}
