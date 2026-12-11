//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("The stable roof hatch above the Looming Stag");
    addDecorator("village large house");
    addItem("/lib/environment/items/objects/ladder.c", "west");
    addExit("down", "/areas/linwaeth/looming-stag/0x0.c");
    addExit("east", "/areas/linwaeth/market-rooftops/1x1.c");
}
