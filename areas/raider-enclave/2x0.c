//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setShortDescription("The raider enclave's guarded outer yard");
    addExit("west", "/areas/raider-enclave/1x0.c");
    addExit("north", "/areas/raider-enclave/2x1.c");
}
