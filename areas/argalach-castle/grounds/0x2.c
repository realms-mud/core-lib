//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/keep.c");
    setShortDescription("the northwest tower of Argalach Castle");
    addExit("west",
        "/lib/modules/domains/trading/ports/argalach-castle.c");
    addExit("east", "/areas/argalach-castle/grounds/1x2.c");
}
