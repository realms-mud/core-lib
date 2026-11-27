//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/items/item.c";

protected void Setup()
{
    set("name", "Lowenna's ewe's-milk cheese");
    set("short", "a round of ewe's-milk cheese");
    set("aliases", ({ "ewe's-milk cheese", "cheese" }));
    set("long", "A firm round of ewe's-milk cheese, wrapped for travel.");
    set("weight", 1);
    set("value", 1);
}
