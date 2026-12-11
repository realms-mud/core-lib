//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("ambush cairn");
    addAlias("cairn");
    addDescriptionTemplate("a low cairn of three name-marked stones");
    addItemTemplate("Three names are cut into the weathered stones: "
        "Heddan, Lendral, and Androvar. An Aegis escort leaves a fresh "
        "stone when the road brings them past.");
    addSomeLightDescriptionTemplate("a low cairn beside the road");
    addDimLightDescriptionTemplate("three stones stacked in a low cairn");
}
