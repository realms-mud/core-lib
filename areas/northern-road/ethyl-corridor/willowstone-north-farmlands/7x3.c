//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addItem("/lib/environment/items/objects/hay-bale.c", "west");
    addDecorator("village road corner NW");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/6x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/7x2.c");
}
