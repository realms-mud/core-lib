//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/items/item.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    set("name", "Gray Wolf token");
    set("short", "a Gray Wolf token");
    set("aliases", ({ "gray wolf token", "wolf token", "token" }));
    set("long", "A small iron token stamped with the Gray Wolf road "
        "unit's mark. It grants no authority, but identifies its bearer "
        "as a friend of the road watch.");
    set("weight", 1);
    set("value", 1);
}
