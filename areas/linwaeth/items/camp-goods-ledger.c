//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("camp goods ledger");
    addAlias("trade ledger");
    addDescriptionTemplate("a weather-stained ledger with careful marks");
    addItemTemplate("The entries trade firewood, mending, and dried "
        "apples for flour and lamp oil. Several pages are signed by "
        "townsfolk, not stolen from them.");
    addSomeLightDescriptionTemplate("a ledger of small, signed trades");
    addDimLightDescriptionTemplate("a small book beside the fire");
}
