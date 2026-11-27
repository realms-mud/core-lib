//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/shopInventories/baseShop.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    name("The Chandlery");
    welcomeMessage("Rope, canvas, and fittings for a sound voyage");
    shopType("metal");
    addItem("/lib/instances/items/materials/textile/canvas.c");
    addItem("/lib/instances/items/materials/textile/hemp.c");
}
