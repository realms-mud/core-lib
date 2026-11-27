//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addItem("/lib/environment/items/objects/hitching-post.c", "south");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x2.c");
}
