//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/keep.c");
    setShortDescription("the north wall walk of Argalach Castle");
    addExit("west", "/areas/argalach-castle/grounds/0x2.c");
    addExit("east", "/areas/argalach-castle/grounds/2x2.c");
    addExit("south", "/areas/argalach-castle/grounds/1x1.c");
}
