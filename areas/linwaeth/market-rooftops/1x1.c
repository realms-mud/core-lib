//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("A narrow roof walk above Orchard Lane");
    addDecorator("village large house");
    addItem("/areas/linwaeth/items/fitch-roof-marks.c", "north");
    addExit("west", "/areas/linwaeth/market-rooftops/0x1.c");
    addExit("north", "/areas/linwaeth/market-rooftops/1x0.c");
}
