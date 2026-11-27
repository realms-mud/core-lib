//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/items/item.c";

protected void Setup()
{
    set("name", "tide stick");
    set("short", "an old tide stick");
    set("aliases", ({ "tide stick", "shore stick" }));
    set("long", "This old wooden stick bears tide marks and is valuable "
        "to Anor's chapel.");
    set("weight", 1);
    set("value", 1);
}
