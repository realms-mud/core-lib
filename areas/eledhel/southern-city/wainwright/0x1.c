//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public string queryVehicleConstructionYardType()
{
    return "wainwright";
}

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior-shop.c");
    addItem("/lib/environment/items/lighting/window.c", "west");
    addObject("/areas/eledhel/southern-city/characters/streets/"
        "halwen.c");

    addExitWithDoor("east", "/areas/eledhel/southern-city/17x8.c");
}
