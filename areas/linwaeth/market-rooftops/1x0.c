//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription(
        "The market ridge, with a distant view of Kell's transfer ground");
    addDecorator("village market");
    addItem(
        "/areas/linwaeth/items/transfer-ground-sightline.c", "south");
    addExit("south", "/areas/linwaeth/market-rooftops/1x1.c");
    addExit("east", "/areas/linwaeth/market-rooftops/2x0.c");
}
