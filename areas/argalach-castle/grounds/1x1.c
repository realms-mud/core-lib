//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/keep.c");
    setShortDescription("the upper courtyard of Argalach Castle");
    addExit("north", "/areas/argalach-castle/grounds/1x2.c");
    addExit("east", "/areas/argalach-castle/grounds/2x1.c");
    addExit("south", "/areas/argalach-castle/grounds/1x0.c");
}
