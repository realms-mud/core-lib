//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The inner compound behind the palisade");
    addExit("south", "/areas/raider-enclave/1x0.c");
    addExit("east", "/areas/raider-enclave/2x1.c");
}
