//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/keep.c");
    setShortDescription("the inner yard of Argalach Castle");
    addExit("north", "/areas/argalach-castle/grounds/2x2.c");
    addExit("west", "/areas/argalach-castle/grounds/1x1.c");
    addExit("south", "/areas/argalach-castle/grounds/2x0.c");
}
