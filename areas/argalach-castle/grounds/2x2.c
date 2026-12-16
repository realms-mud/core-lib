//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/keep.c");
    setShortDescription("the northeast tower of Argalach Castle");
    addExit("west", "/areas/argalach-castle/grounds/1x2.c");
    addExit("south", "/areas/argalach-castle/grounds/2x1.c");
}
