//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("cheese shelves");
    addAlias("shelves");
    addDescriptionTemplate("wooden shelves holding rounds of cheese");
    addItemTemplate("Rounds of ewe's-milk cheese rest on the shelves. "
        "A narrow gap behind them opens into an older passage.");
    addSomeLightDescriptionTemplate("shelves of ewe's-milk cheese");
    addDimLightDescriptionTemplate("wooden shelves in the cool chamber");
}
