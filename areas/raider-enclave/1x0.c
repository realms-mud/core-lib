//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    mapping state = getService("domain")->getNpcEnclaveState();
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A defended timber palisade guards the enclave");
    addExit("west", "/areas/raider-enclave/0x0.c");
    addExit("east", "/areas/raider-enclave/2x0.c");
    if (mappingp(state) && state["breached"])
    {
        addExit("north", "/areas/raider-enclave/1x1.c");
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setEnclaveBreached(int breached)
{
    if (breached)
    {
        addExit("north", "/areas/raider-enclave/1x1.c");
    }
    else if (mappingp(exits["default"]))
    {
        m_delete(exits["default"], "north");
    }
}
