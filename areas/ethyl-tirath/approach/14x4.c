//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/landforms/knoll.c", "center");
    addFeature("/lib/environment/features/trees/ash-stand.c", "south");
    addItem("/lib/environment/items/objects/sighting-tube.c", "north");
    addDecorator("village tree");
    addExit("west", "/areas/ethyl-tirath/approach/13x4.c");
}
