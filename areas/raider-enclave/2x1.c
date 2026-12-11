//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The raider barracks overlooking the compound");
    addExit("south", "/areas/raider-enclave/2x0.c");
    addExit("west", "/areas/raider-enclave/1x1.c");
}
